#include "../LinkPopup.hpp"
#include "../Links.hpp"
#include "../Switcher.hpp"
#include "../UI.hpp"

#include <Geode/binding/CCTextInputNode.hpp>
#include <Geode/binding/EditLevelLayer.hpp>
#include <Geode/binding/GJGameLevel.hpp>
#include <Geode/modify/EditLevelLayer.hpp>

using namespace geode::prelude;

// Front page of a created level: link button and switch button, bottom left
class $modify(LinkEditLevelLayer, EditLevelLayer) {
    bool init(GJGameLevel* level) {
        if (!EditLevelLayer::init(level)) return false;

        auto menu = CCMenu::create();
        menu->setID("buttons-menu"_spr);
        menu->setAnchorPoint({ 0.f, 0.f });
        menu->setPosition({ 8.f, 8.f });
        menu->setContentSize({ 100.f, 44.f });
        menu->setLayout(
            RowLayout::create()
                ->setGap(8.f)
                ->setAxisAlignment(AxisAlignment::Start)
        );

        auto switchButton = CCMenuItemExt::createSpriteExtra(
            ui::buttonSprite("switch-icon.png"_spr),
            [this](auto) { this->openLinkedLevel(); }
        );
        switchButton->setID("switch-button"_spr);
        menu->addChild(switchButton);

        auto linkButton = CCMenuItemExt::createSpriteExtra(
            ui::buttonSprite("link-icon.png"_spr),
            [this](auto) { this->openLinkPopup(); }
        );
        linkButton->setID("link-button"_spr);
        menu->addChild(linkButton);

        menu->updateLayout();
        this->addChild(menu, 10);

        ui::listenForSwitchKey(this, [this] { this->openLinkedLevel(); });

        return true;
    }

    // same job as the game's closeTextInputs, which can't be called on iOS
    void unfocusTextInputs() {
        for (auto input : CCArrayExt<CCTextInputNode*>(m_textInputs)) {
            input->onClickTrackNode(false);
        }
    }

    void openLinkPopup() {
        this->unfocusTextInputs();
        if (auto popup = LinkPopup::create(m_level)) popup->show();
    }

    void openLinkedLevel() {
        if (m_exiting) return;

        int id = links::getLinkedID(m_level);
        if (id <= 0) {
            this->openLinkPopup();
            return;
        }

        // keep any name or description edits before leaving the page
        this->unfocusTextInputs();
        this->verifyLevelName();

        links::markUsed(m_level);
        Switcher::get().openOnlinePage(id);
    }
};
