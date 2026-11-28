#pragma once

#include <Geode/Geode.hpp>

#include <functional>

namespace ui {
    // A button sprite made of the game's own green button with one of our icons on it
    cocos2d::CCSprite* buttonSprite(char const* iconFile);

    // True if `layer` is the screen the player is looking at, with no popup over it
    bool isFrontmost(cocos2d::CCNode* layer);

    // Runs `action` when the switch keybind is pressed while `layer` is frontmost.
    // The listener is removed together with the layer
    void listenForSwitchKey(cocos2d::CCNode* layer, std::function<void()> action);
}
