#pragma once

#include <Geode/Geode.hpp>

// Stores and looks up the links between your created levels and online levels.
namespace links {
    // The online level ID linked to this level, or 0 if it has no link
    int getLinkedID(GJGameLevel* level);

    // Links a created level to an online level ID. Pass 0 to unlink
    void setLinkedID(GJGameLevel* level, int onlineID);

    // Whether this level is one of your created levels
    bool isCreatedLevel(GJGameLevel* level);

    // The created level linked to the given online ID, or nullptr.
    // If several copies share the ID, the one you used last wins
    GJGameLevel* findCopy(int onlineID);

    // Remembers the copy you used last
    void markUsed(GJGameLevel* copy);
}
