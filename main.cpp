#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class $modify(CustomTitleMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        auto mod = Mod::get();
        if (!mod->getSettingValue<bool>("enabled")) return true;

        auto text = mod->getSettingValue<std::string>("title-text");
        if (text.empty()) return true;

        // "main-title" is the logo's ID, provided by Node IDs
        auto logo = this->getChildByID("main-title");
        if (!logo) {
            log::warn("main-title not found, keeping the original logo");
            return true;
        }

        auto fontName = mod->getSettingValue<std::string>("font");
        char const* font = "goldFont.fnt";
        if (fontName == "Big") font = "bigFont.fnt";
        else if (fontName == "Chat") font = "chatFont.fnt";

        auto label = CCLabelBMFont::create(text.c_str(), font);
        if (!label) return true;

        auto scale = static_cast<float>(mod->getSettingValue<double>("scale"));
        auto maxWidth = CCDirector::get()->getWinSize().width - 60.f;
        auto width = label->getContentSize().width;
        if (width > 0.f && width * scale > maxWidth) {
            scale = maxWidth / width;
        }

        label->setScale(scale);
        label->setColor(mod->getSettingValue<ccColor3B>("color"));
        label->setPosition(logo->getPosition());
        label->setID("custom-title"_spr);
        this->addChild(label, logo->getZOrder());

        logo->setVisible(false);
        return true;
    }
};
