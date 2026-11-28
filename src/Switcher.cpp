#include "Switcher.hpp"
#include "SwapLayer.hpp"

#include <Geode/binding/EditLevelLayer.hpp>
#include <Geode/binding/FMODAudioEngine.hpp>
#include <Geode/binding/GJGameLevel.hpp>
#include <Geode/binding/GJSearchObject.hpp>
#include <Geode/binding/GameLevelManager.hpp>
#include <Geode/binding/LevelInfoLayer.hpp>
#include <Geode/binding/PlayLayer.hpp>

using namespace geode::prelude;

namespace {
    // A request older than this is considered lost and may be replaced
    constexpr auto REQUEST_TIMEOUT = std::chrono::seconds(15);

    bool hasLevelData(GJGameLevel* level) {
        return level && !level->m_levelString.empty();
    }
}

Switcher& Switcher::get() {
    // never destroyed on purpose: it holds cocos objects, which must not be
    // released while the game is shutting down
    static auto instance = new Switcher();
    return *instance;
}

void Switcher::openOnlinePage(int onlineID) {
    this->request(onlineID, Goal::Page);
}

void Switcher::playOnline(int onlineID) {
    this->request(onlineID, Goal::Play);
}

void Switcher::prefetch(int onlineID) {
    this->request(onlineID, Goal::Prefetch);
}

void Switcher::request(int onlineID, Goal goal) {
    if (onlineID <= 0 || m_swapping) return;

    if (m_step != Step::Idle) {
        bool expired = std::chrono::steady_clock::now() - m_started > REQUEST_TIMEOUT;
        // a prefetch runs in the background, so a real switch may replace it
        bool replaceable = m_goal == Goal::Prefetch && goal != Goal::Prefetch;

        if (!expired && !replaceable && this->stillOnSameScene()) {
            Notification::create("Still loading the level...", NotificationIcon::Info)->show();
            return;
        }
        this->reset();
    }

    auto saved = GameLevelManager::sharedState()->getSavedLevel(onlineID);

    // use what is already on disk whenever possible
    if (goal == Goal::Page && saved) {
        this->showPage(saved);
        return;
    }
    if (hasLevelData(saved)) {
        if (goal == Goal::Play) this->swapGameplay(saved);
        return;
    }

    m_goal = goal;
    m_id = onlineID;
    m_started = std::chrono::steady_clock::now();
    m_origin = CCDirector::get()->getRunningScene();
    m_info = saved;

    m_notification = Notification::create(
        fmt::format("Loading level {}...", onlineID),
        NotificationIcon::Loading,
        15.f
    );
    m_notification->show();

    if (saved) {
        this->download();
    }
    else {
        // searching first gets the full level details, such as the creator name
        this->search();
    }
}

void Switcher::search() {
    auto glm = GameLevelManager::sharedState();

    m_step = Step::Searching;
    m_oldManagerDelegate = glm->m_levelManagerDelegate;
    glm->m_levelManagerDelegate = this;

    glm->getOnlineLevels(
        GJSearchObject::create(SearchType::Search, fmt::format("{}", m_id))
    );
}

void Switcher::download() {
    auto glm = GameLevelManager::sharedState();

    m_step = Step::Downloading;
    m_oldDownloadDelegate = glm->m_levelDownloadDelegate;
    glm->m_levelDownloadDelegate = this;

    glm->downloadLevel(m_id, false, 0);
}

void Switcher::onSearchResults(CCArray* levels) {
    if (m_step != Step::Searching) return;

    if (!this->stillOnSameScene()) {
        this->reset();
        return;
    }

    GJGameLevel* found = nullptr;
    if (levels) {
        for (auto level : CCArrayExt<GJGameLevel*>(levels)) {
            if (level->m_levelID.value() == m_id) {
                found = level;
                break;
            }
        }
    }

    if (!found) {
        this->fail("No online level has that ID");
        return;
    }

    m_info = found;
    this->releaseDelegates();

    if (m_goal == Goal::Page) {
        Ref<GJGameLevel> level = m_info;
        this->reset();
        this->showPage(level);
        return;
    }

    this->download();
}

void Switcher::loadLevelsFinished(CCArray* levels, char const*) {
    this->onSearchResults(levels);
}

void Switcher::loadLevelsFinished(CCArray* levels, char const*, int) {
    this->onSearchResults(levels);
}

void Switcher::loadLevelsFailed(char const*) {
    if (m_step == Step::Searching) {
        this->fail("Could not find that level. Check the ID and your connection");
    }
}

void Switcher::loadLevelsFailed(char const* key, int) {
    this->loadLevelsFailed(key);
}

void Switcher::levelDownloadFinished(GJGameLevel* downloaded) {
    if (m_step != Step::Downloading) return;
    if (!downloaded || downloaded->m_levelID.value() != m_id) return;

    if (!this->stillOnSameScene()) {
        this->reset();
        return;
    }

    auto glm = GameLevelManager::sharedState();

    // the saved object is the one that keeps your progress
    Ref<GJGameLevel> level = glm->getSavedLevel(m_id);
    if (!hasLevelData(level)) {
        level = downloaded;
        if (level->m_creatorName.empty() && m_info) {
            level->m_creatorName = m_info->m_creatorName;
        }
        glm->saveLevel(level);
    }

    auto goal = m_goal;
    this->reset();

    if (!hasLevelData(level)) {
        Notification::create("The downloaded level was empty", NotificationIcon::Error)->show();
        return;
    }

    if (goal == Goal::Play) {
        // wait a frame so the game finishes its own download handling first
        queueInMainThread([level] {
            Switcher::get().swapGameplay(level);
        });
    }
    else {
        Notification::create("Linked level is ready", NotificationIcon::Success)->show();
    }
}

void Switcher::levelDownloadFailed(int) {
    if (m_step == Step::Downloading) {
        this->fail("Level download failed");
    }
}

void Switcher::showPage(GJGameLevel* level) {
    auto director = CCDirector::get();
    if (director->getIsTransitioning()) return;

    auto editPage = director->getRunningScene()->getChildByType<EditLevelLayer>(0);

    // LevelInfoLayer::init reads this while the scene is being created
    m_pageSource = editPage ? editPage->m_level : nullptr;
    auto scene = LevelInfoLayer::scene(level, false);
    m_pageSource = nullptr;

    // pushed, so the back button can return to where you were
    director->pushScene(CCTransitionFade::create(.5f, scene));
}

bool Switcher::stillOnSameScene() const {
    return m_origin && CCDirector::get()->getRunningScene() == m_origin;
}

void Switcher::releaseDelegates() {
    auto glm = GameLevelManager::sharedState();
    // an old delegate is only safe to restore if its screen still exists
    bool sameScene = this->stillOnSameScene();

    if (glm->m_levelManagerDelegate == static_cast<LevelManagerDelegate*>(this)) {
        glm->m_levelManagerDelegate = sameScene ? m_oldManagerDelegate : nullptr;
    }
    if (glm->m_levelDownloadDelegate == static_cast<LevelDownloadDelegate*>(this)) {
        glm->m_levelDownloadDelegate = sameScene ? m_oldDownloadDelegate : nullptr;
    }

    m_oldManagerDelegate = nullptr;
    m_oldDownloadDelegate = nullptr;
}

void Switcher::reset() {
    this->releaseDelegates();

    if (m_notification) {
        m_notification->cancel();
        m_notification = nullptr;
    }

    m_step = Step::Idle;
    m_id = 0;
    m_origin = nullptr;
    m_info = nullptr;
}

void Switcher::fail(char const* message) {
    this->reset();
    Notification::create(message, NotificationIcon::Error)->show();
}

void Switcher::swapGameplay(GJGameLevel* target) {
    auto director = CCDirector::get();
    auto playLayer = PlayLayer::get();

    if (!target || !playLayer || m_swapping || director->getIsTransitioning()) return;

    this->reset();

    m_target = target;
    m_swapping = true;

    // quit normally so attempts and progress are saved
    playLayer->onQuit();

    // replace the menu that onQuit queued with a short loading scene. The new
    // level is only created after the old one has been fully destroyed
    director->replaceScene(SwapLayer::scene());
}

void Switcher::finishSwap() {
    if (!m_swapping || !m_target) return;

    // onQuit may have started the menu music
    FMODAudioEngine::sharedEngine()->stopAllMusic(true);

    m_swapping = false;
    // PlayLayer::init checks isSwapTarget while the scene is being created
#if GEODE_COMP_GD_VERSION < 22090
    auto scene = PlayLayer::scene(m_target, false, false);
#else
    auto scene = PlayLayer::scene(m_target, false);
#endif
    m_target = nullptr;

    CCDirector::get()->replaceScene(scene);
}
