#include "modelManager.h"
#include <util/UUID.h>

namespace sage {

	std::vector<modelManager::modelObject> modelManager::models;
	std::unordered_map<std::string, uint64_t> modelManager::handleMap;


	uint64_t modelManager::fetchHandle(std::string path){
		auto it = handleMap.find(path);
		if (it != handleMap.end()) {
			return it->second;
		}
		return 0;
	}
	int modelManager::fetchIndex(uint64_t UUID){
		for (int i = 0; i < models.size(); i++) {
			if (models[i].handle == UUID) return i;
		}
		return -1;
	}
	bool modelManager::validateIndexID(int& index, uint64_t uuid){
		// out of range - removed for performance, just try and be safe
		if (index < 0 || index >= (int)models.size()) {
			index = fetchIndex(uuid);
			return false; 
		}

		// ids match, return true
		if (uuid == models[index].handle) return true;

		// fetch valid idex and return false
		index = fetchIndex(uuid);
		return false;
	}

	void modelManager::draw(Shader& shader, glm::mat4 global, int index){
		models[index].model->draw(shader, global);
	}

	void modelManager::draw(Shader& shader, glm::mat4 global, glm::mat4 prevGlobal, int index){
		models[index].model->draw(shader, global, prevGlobal);
	}
	
	
	uint64_t modelManager::create(std::string path){
		uint64_t nUUID = fetchHandle(path);

		// if uuid is zero then we create a new texture
		if (nUUID == 0) {
			nUUID = UUID::returnHandle(); // assign handle
			handleMap[path] = nUUID; // map path to handle
			
			// create the texture object and add a reference
			modelObject newObject;
			newObject.referenceCount += 1;
			newObject.path = path;
			newObject.handle = nUUID; 			// uuid for lookup
			newObject.model = new Model(path.c_str());
			//newObject.Texture->create(path.c_str(), type.c_str(), slot);

			models.push_back(newObject);
		}
		else {
			int index = fetchIndex(nUUID);
			if (index != -1) {
				models[index].referenceCount++;
			}
		}

		return nUUID;
	}


	void modelManager::remove(uint64_t uuid){
		int index = fetchIndex(uuid);

		remove(index);
	}

	void modelManager::remove(int index){

		if (index < 0 || index >= (int)models.size()) return;

		models[index].referenceCount -= 1;

		if (models[index].referenceCount <= 0) {
			// erase the item in map
			auto handleIt = handleMap.find(models[index].path);
			if (handleIt != handleMap.end()) {
				handleMap.erase(handleIt);
			}
			// erase model
			delete models[index].model;
			models[index].model = nullptr;
			models.erase(models.begin() + index);
		}
	}

}