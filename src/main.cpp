#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>
#include <Geode/utils/web.hpp>
#include <Geode/utils/async.hpp>
#include "ListManager.h"
#include <string>
using namespace geode::prelude;

class $modify(MenuLayer) {

	struct Fields {
		async::TaskHolder<web::WebResponse> m_listener;
	};

	bool init() {
		if (!MenuLayer::init()) return false;

		if (ListManager::firstTimeOpen) {
			return true;
		}

		m_fields->m_listener.spawn(
			web::WebRequest().get("https://api.aredl.net/v2/api/aredl/levels"),
			[](web::WebResponse res) {
				ListManager::firstTimeOpen = true;

				auto json = res.json();
				if (!res.ok() || !json || !ListManager::parseList(json.unwrap())) {
					ListManager::filterType = -2;
					FLAlertLayer::create(
						"What the??",
						"<cr>Could not load data from AREDL.</c>\nThe API could be down, but chances are, your internet just sucks.\n\n<cg>Restart your game to try again.</c>\n\n<cb>-Grandpa Demon</c>",
						"OK"
					)->show();
					return;
				}

				ListManager::filterType = -1;
			}
		);

		return true;
	}
};
