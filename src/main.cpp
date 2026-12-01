#include <Geode/Geode.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/utils/general.hpp>

using namespace geode::prelude;

static void copyLevelDetails(GJGameLevel* level) {
    if (!level) return;

    auto format = Mod::get()->getSettingValue<std::string>("copy-format");
    auto idStr = std::to_string(level->m_levelID.value());
    std::string result = idStr;

    if (format == "Name and ID") {
        result = fmt::format("{} ({})", level->m_levelName, idStr);
    } else if (format == "Full Info") {
        result = fmt::format("{} by {} - ID: {}", level->m_levelName, level->m_creatorName, idStr);
    }

    clipboard::write(result);

    if (Mod::get()->getSettingValue<bool>("play-sound")) {
        FMODAudioEngine::sharedEngine()->playEffect("crystal01.ogg");
    }

    Notification::create(
        fmt::format("Copied: {}", result),
        NotificationIcon::Success
    )->show();
}

class $modify(QuickCopyLevelInfoLayer, LevelInfoLayer) {
    bool init(GJGameLevel* level, bool challenge) {
        if (!LevelInfoLayer::init(level, challenge)) {
            return false;
        }

        auto spr = CCSprite::createWithSpriteFrameName("GJ_copyBtn_001.png");
        spr->setScale(0.75f);

        auto btn = CCMenuItemSpriteExtra::create(
            spr,
            this,
            menu_selector(QuickCopyLevelInfoLayer::onCopyClick)
        );
        btn->setID("quick-copy-btn"_spr);

        if (auto leftMenu = this->getChildByID("left-side-menu")) {
            leftMenu->addChild(btn);
            leftMenu->updateLayout();
        }

        return true;
    }

    void onCopyClick(CCObject*) {
        copyLevelDetails(m_level);
    }
};

class $modify(QuickCopyPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto spr = CCSprite::createWithSpriteFrameName("GJ_copyBtn_001.png");
        spr->setScale(0.75f);

        auto btn = CCMenuItemSpriteExtra::create(
            spr,
            this,
            menu_selector(QuickCopyPauseLayer::onCopyClick)
        );
        btn->setID("quick-copy-pause-btn"_spr);

        if (auto leftMenu = this->getChildByID("left-button-menu")) {
            leftMenu->addChild(btn);
            leftMenu->updateLayout();
        }
    }

    void onCopyClick(CCObject*) {
        if (auto playLayer = PlayLayer::get()) {
            copyLevelDetails(playLayer->m_level);
        }
    }
};
