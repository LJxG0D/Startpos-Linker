#include "LinkPopup.hpp"
#include "Links.hpp"
#include "Switcher.hpp"

#include <Geode/binding/ButtonSprite.hpp>
#include <Geode/binding/GJGameLevel.hpp>
#include <Geode/ui/Button.hpp>
#include <Geode/ui/Notification.hpp>

using namespace geode::prelude;

LinkPopup* LinkPopup::create(GJGameLevel* level) {
    auto ret = new LinkPopup();
    if (ret->init(level)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool LinkPopup::init(GJGameLevel* level) {
    if (!Popup::init(300.f, 170.f)) return false;

    m_level = level;
    this->setTitle("Link Level");

    int linked = links::getLinkedID(level);
    // levels you copied remember the ID of the level they came from
    int original = level->m_originalLevel.value();
    int prefill = linked > 0 ? linked : original;

    char const* hintText = "Enter the online level ID";
    if (linked > 0) hintText = "Currently linked to this ID";
    else if (original > 0) hintText = "Filled in with the level you copied";

    auto hint = CCLabelBMFont::create(hintText, "chatFont.fnt");
    hint->setScale(.7f);
    m_mainLayer->addChildAtPosition(hint, Anchor::Center, { 0.f, 30.f });

    m_input = TextInput::create(180.f, "Level ID");
    m_input->setCommonFilter(CommonFilter::Uint);
    m_input->setMaxCharCount(10);
    if (prefill > 0) m_input->setString(fmt::format("{}", prefill));
    m_mainLayer->addChildAtPosition(m_input, Anchor::Center, { 0.f, 2.f });

    auto linkButton = Button::createWithNode(
        ButtonSprite::create("Link", "goldFont.fnt", "GJ_button_01.png", .8f),
        [this](Button*) { this->save(); }
    );
    m_mainLayer->addChildAtPosition(
        linkButton, Anchor::Bottom, { linked > 0 ? 55.f : 0.f, 30.f }
    );

    if (linked > 0) {
        auto unlinkButton = Button::createWithNode(
            ButtonSprite::create("Unlink", "goldFont.fnt", "GJ_button_06.png", .8f),
            [this](Button*) { this->unlink(); }
        );
        m_mainLayer->addChildAtPosition(unlinkButton, Anchor::Bottom, { -55.f, 30.f });
    }

    return true;
}

void LinkPopup::save() {
    auto parsed = numFromString<int>(m_input->getString());
    if (parsed.isErr() || parsed.unwrap() <= 0) {
        Notification::create("Enter a valid level ID", NotificationIcon::Error)->show();
        return;
    }

    int id = parsed.unwrap();
    links::setLinkedID(m_level, id);
    Notification::create(fmt::format("Linked to level {}", id), NotificationIcon::Success)->show();

    this->onClose(nullptr);
    Switcher::get().prefetch(id);
}

void LinkPopup::unlink() {
    links::setLinkedID(m_level, 0);
    Notification::create("Level unlinked", NotificationIcon::Success)->show();
    this->onClose(nullptr);
}
