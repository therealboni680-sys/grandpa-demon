#ifndef LISTMANAGER_H
#define LISTMANAGER_H
#include <vector>
#include <string>
#include <algorithm>
#include <Geode/Geode.hpp>

using namespace geode::prelude;

class ListManager {
    public:
        inline static std::vector<int> demonIDList;
        inline static bool firstTimeOpen;
        inline static int filterType;
        inline static bool isSupremeSearching;

        inline static bool parseList(matjson::Value const& json) {
            if (!json.isArray()) return false;

            std::vector<std::pair<int, int>> entries;
            for (auto const& level : json) {
                auto id = level["level_id"].asInt();
                auto pos = level["position"].asInt();
                if (!id || !pos) continue;
                entries.emplace_back(static_cast<int>(pos.unwrap()), static_cast<int>(id.unwrap()));
            }
            std::sort(entries.begin(), entries.end());

            demonIDList.clear();
            for (auto const& [pos, id] : entries) {
                // 2 player levels appear twice with the same ID, keep the highest one
                if (getPositionOfID(id) == -1) demonIDList.push_back(id);
            }

            // the mod needs at least the top 500
            return demonIDList.size() >= 500;
        }

        inline static int getPositionOfID(int id) {
            for (unsigned int i = 0; i < demonIDList.size(); i++) {
                if (demonIDList.at(i) == id) return i;
            }

            return -1;
        }

        inline static CCSprite* getSpriteFromPosition(int pos, bool hasText) {
            if (pos <= 499 &&
                pos > 249) {
                    if (hasText) {
                        return CCSprite::createWithSpriteFrameName("GrD_demon0_text.png"_spr);
                    } else {
                        return CCSprite::createWithSpriteFrameName("GrD_demon0.png"_spr);
                    }
                }

            if (pos <= 249 &&
                pos > 149) {
                    if (hasText) {
                        return CCSprite::createWithSpriteFrameName("GrD_demon1_text.png"_spr);
                    } else {
                        return CCSprite::createWithSpriteFrameName("GrD_demon1.png"_spr);
                    }
                }

            if (pos <= 149 &&
                pos > 74) {
                    if (hasText) {
                        return CCSprite::createWithSpriteFrameName("GrD_demon2_text.png"_spr);
                    } else {
                        return CCSprite::createWithSpriteFrameName("GrD_demon2.png"_spr);
                    }
                }
            if (pos <= 74 &&
                pos > 24) {
                    if (hasText) {
                        return CCSprite::createWithSpriteFrameName("GrD_demon3_text.png"_spr);
                    } else {
                        return CCSprite::createWithSpriteFrameName("GrD_demon3.png"_spr);
                    }
                }
            if (pos <= 24 &&
                pos > 0) {
                    if (hasText) {
                        return CCSprite::createWithSpriteFrameName("GrD_demon4_text.png"_spr);
                    } else {
                        return CCSprite::createWithSpriteFrameName("GrD_demon4.png"_spr);
                    }
                }
            if (pos == 0) {
                if ((Mod::get()->getSettingValue<bool>("grandpa-demon-disable"))) {
                    if (hasText) {
                        return CCSprite::createWithSpriteFrameName("GrD_demon4_text.png"_spr);
                    } else {
                        return CCSprite::createWithSpriteFrameName("GrD_demon4.png"_spr);
                    }
                } else {
                    if (hasText) {
                        return CCSprite::createWithSpriteFrameName("GrD_demon5_text.png"_spr);
                    } else {
                        return CCSprite::createWithSpriteFrameName("GrD_demon5.png"_spr);
                    }
                }
            }

            return nullptr;
        }

        inline static GJSearchObject* getSearchObject(int upper, int lower) {
            std::stringstream download;
            bool first = true;
            if (!(upper == 0 && lower == 0)) {
                for (unsigned int i = upper; i > lower; i--) {
                    if (!first) {
                        download << ",";
                    }
                    download << std::to_string(ListManager::demonIDList.at(i));
                    first = false;
                }
            } else {
                download << std::to_string(ListManager::demonIDList.at(0));
            }
            
            download << "&gameVersion=22";
            GJSearchObject* searchObj = GJSearchObject::create(SearchType::Type19, download.str());
            return searchObj;
        }   

        
};

#endif
