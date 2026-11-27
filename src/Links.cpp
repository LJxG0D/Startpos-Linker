#include "Links.hpp"

#include <Geode/binding/GJGameLevel.hpp>
#include <Geode/binding/LocalLevelManager.hpp>
#include <Geode/cocos/robtop/xml/DS_Dictionary.h>
#include <Geode/modify/GJGameLevel.hpp>

#include <unordered_map>

using namespace geode::prelude;

namespace {
    // Key written into each linked level's save data
    constexpr char const* SAVE_KEY = "startpos-linker-id";

    // Online ID -> copy used most recently during this game session
    std::unordered_map<int, Ref<GJGameLevel>> s_lastUsed;
}

// The link is saved inside the level itself, so it survives renaming,
// reordering and moving the level between folders.
class $modify(LinkedLevel, GJGameLevel) {
    struct Fields {
        int m_linkedID = 0;
    };

    void encodeWithCoder(DS_Dictionary* dict) {
        GJGameLevel::encodeWithCoder(dict);

        if (m_fields->m_linkedID > 0) {
            dict->setIntegerForKey(SAVE_KEY, m_fields->m_linkedID);
        }
    }

    void dataLoaded(DS_Dictionary* dict) {
        GJGameLevel::dataLoaded(dict);

        // returns 0 when the key is missing
        m_fields->m_linkedID = dict->getIntegerForKey(SAVE_KEY);
    }

    // Used when a level is duplicated, so the new copy keeps the link
    void copyLevelInfo(GJGameLevel* other) {
        GJGameLevel::copyLevelInfo(other);

        if (other) {
            m_fields->m_linkedID =
                static_cast<LinkedLevel*>(other)->m_fields->m_linkedID;
        }
    }
};

namespace links {
    int getLinkedID(GJGameLevel* level) {
        if (!level) return 0;
        return static_cast<LinkedLevel*>(level)->m_fields->m_linkedID;
    }

    void setLinkedID(GJGameLevel* level, int onlineID) {
        if (!level) return;
        static_cast<LinkedLevel*>(level)->m_fields->m_linkedID = onlineID;
        if (onlineID > 0) markUsed(level);
    }

    bool isCreatedLevel(GJGameLevel* level) {
        if (!level) return false;
        if (level->m_levelType == GJLevelType::Editor) return true;

        auto local = LocalLevelManager::sharedState()->m_localLevels;
        return local && local->containsObject(level);
    }

    GJGameLevel* findCopy(int onlineID) {
        if (onlineID <= 0) return nullptr;

        auto local = LocalLevelManager::sharedState()->m_localLevels;
        if (!local) return nullptr;

        if (auto it = s_lastUsed.find(onlineID); it != s_lastUsed.end()) {
            GJGameLevel* level = it->second;
            // it may have been deleted or relinked since
            if (local->containsObject(level) && getLinkedID(level) == onlineID) {
                return level;
            }
            s_lastUsed.erase(it);
        }

        for (auto level : CCArrayExt<GJGameLevel*>(local)) {
            if (getLinkedID(level) == onlineID) return level;
        }
        return nullptr;
    }

    void markUsed(GJGameLevel* copy) {
        auto id = getLinkedID(copy);
        if (id > 0) s_lastUsed[id] = copy;
    }
}
