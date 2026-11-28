#pragma once

#include <Geode/Geode.hpp>
#include <Geode/binding/LevelDownloadDelegate.hpp>
#include <Geode/binding/LevelManagerDelegate.hpp>
#include <Geode/ui/Notification.hpp>

#include <chrono>

// Handles moving between levels: fetching online levels when needed,
// opening front pages and swapping the level you are playing.
class Switcher : public LevelDownloadDelegate, public LevelManagerDelegate {
public:
    static Switcher& get();

    // Show the front page of an online level
    void openOnlinePage(int onlineID);

    // Leave the level being played and start this online level
    void playOnline(int onlineID);

    // Download an online level in advance so the first switch is instant
    void prefetch(int onlineID);

    // Leave the level being played and start `target`
    void swapGameplay(GJGameLevel* target);

    // True while the old PlayLayer is being closed for a swap
    bool isSwapping() const { return m_swapping; }

    // True if `level` is the one a swap is currently starting
    bool isSwapTarget(GJGameLevel* level) const { return level && m_target == level; }

    // While a front page is being created: the copy it was opened from
    GJGameLevel* pageSource() const { return m_pageSource; }

    // Called by the loading scene once the old level is gone
    void finishSwap();

protected:
    void levelDownloadFinished(GJGameLevel* level) override;
    void levelDownloadFailed(int response) override;
    void loadLevelsFinished(cocos2d::CCArray* levels, char const* key) override;
    void loadLevelsFinished(cocos2d::CCArray* levels, char const* key, int type) override;
    void loadLevelsFailed(char const* key) override;
    void loadLevelsFailed(char const* key, int type) override;

private:
    enum class Goal { Page, Play, Prefetch };
    enum class Step { Idle, Searching, Downloading };

    void request(int onlineID, Goal goal);
    void search();
    void download();
    void onSearchResults(cocos2d::CCArray* levels);
    void showPage(GJGameLevel* level);
    bool stillOnSameScene() const;
    void releaseDelegates();
    void reset();
    void fail(char const* message);

    Step m_step = Step::Idle;
    Goal m_goal = Goal::Page;
    int m_id = 0;
    std::chrono::steady_clock::time_point m_started;

    // Scene the request was made from; leaving it cancels the request
    geode::Ref<cocos2d::CCScene> m_origin;
    geode::Ref<GJGameLevel> m_info;
    geode::Ref<geode::Notification> m_notification;

    LevelDownloadDelegate* m_oldDownloadDelegate = nullptr;
    LevelManagerDelegate* m_oldManagerDelegate = nullptr;

    geode::Ref<GJGameLevel> m_pageSource;
    geode::Ref<GJGameLevel> m_target;
    bool m_swapping = false;
};
