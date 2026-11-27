#pragma once

#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/ui/TextInput.hpp>

// Popup for entering the online level ID a created level is linked to
class LinkPopup : public geode::Popup {
public:
    static LinkPopup* create(GJGameLevel* level);

protected:
    bool init(GJGameLevel* level);
    void save();
    void unlink();

    geode::Ref<GJGameLevel> m_level;
    geode::TextInput* m_input = nullptr;
};
