#include "lights.h"

namespace sage {
	std::vector<swLights::light> swLights::lights;
	std::vector<uint64_t> swLights::IDs;
	SSBO swLights::LIGHTSSBO;

	void swLights::create(GLint slot){
		LIGHTSSBO.create(GL_DYNAMIC_DRAW, NULL, sizeof(light), slot);
	}

	void swLights::destroy(){
		lights.clear();
		IDs.clear();
		LIGHTSSBO.Delete();
	}

	void swLights::createLight(light nLight, uint64_t ID){
		IDs.push_back(ID);
		lights.push_back(nLight);
	}

	// a map would be ideal but this is fine for now
	void swLights::deleteLight(light nLight, uint64_t ID){
		if (IDs.size() != lights.size()) return;

		for (size_t i = 0; i < IDs.size(); i++) {
			if (IDs[i] != ID) continue;

			lights.erase(lights.begin() + i);
			IDs.erase(IDs.begin() + i);

		}
	}

	void swLights::upload(){
		LIGHTSSBO.update(lights.data(), lights.size() * sizeof(light));
	}

	void swLights::clear(){
		lights.clear();
		IDs.clear();
		LIGHTSSBO.update(NULL, sizeof(light));
	}
}