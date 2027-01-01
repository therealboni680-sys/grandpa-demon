#include <Geode/Bindings.hpp>
#include <Geode/modify/LevelCell.hpp>
#include "ListManager.h"
#include "EffectsManager.h"

using namespace geode::prelude;

class $modify(LevelCell) {

    // use m_mainLayer as parent
    void loadCustomLevelCell() {
        LevelCell::loadCustomLevelCell();

        if (ListManager::demonIDList.size() == 0) {
            return;
        }

        if (m_level->m_stars != 10) {
            return;
        }

        int aredlPos = ListManager::getPositionOfID(m_level->m_levelID.value());
        if (aredlPos == -1 || aredlPos > 499) {
            return;
        }

        GJDifficultySprite* originalIcon = nullptr;
        CCNode* layer = nullptr;

        for (auto child : CCArrayExt<CCNode*>(m_mainLayer->getChildren())) {
            if (auto icon = child->getChildByType<GJDifficultySprite>(0)) {
                originalIcon = icon;
                layer = child;
                break;
            }
        }

        if (!originalIcon) {
            return;
        }

        CCSprite* newIcon = ListManager::getSpriteFromPosition(aredlPos, false);
        newIcon->setPosition(originalIcon->getPosition());
        newIcon->setZOrder(originalIcon->getZOrder() + 1);

        // hide only the face, so the featured/epic rings stay visible
        originalIcon->setOpacity(0);
        layer->addChild(newIcon);

        if (aredlPos <= 24) {
            EffectsManager::addInfinitySymbol(newIcon->getPosition(), layer, aredlPos);
        }
    }
};
