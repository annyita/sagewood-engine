#include "EntityHandler.h"
#include <util/UUID.h>
#include <util/transform.h>
#include <render/manager/modelManager.h>

namespace sage {

	void entityHandler::create(entity&& entity){
		if (entity.uuid == -1) entity.uuid = UUID::returnHandle();

		entities.push_back(std::move(entity));
	}

	void entityHandler::remove(int index){
		if (index < 0 || index > static_cast<int>(entities.size()) || entities.empty()) return;

		modelManager::validateIndexID(entities[index].render.renderIndex, entities[index].render.renderid);
		if (modelManager::isIndexValid(entities[index].render.renderIndex)) {
			modelManager::remove(entities[index].render.renderIndex);
		}

		//	std::cout << "(entityHandler::remove) out of bounds - ind: " << entities[index].render.renderIndex << std::endl;
		// return;

		entities.erase(entities.begin() + index);	
	}

	void entityHandler::transform(glm::vec3 position, glm::vec3 rotation, glm::vec3 scale, int index){
		entities[index].transform.position = position;
		entities[index].transform.rotation = rotation;
		entities[index].transform.scale = scale;

		entities[index].transform.matrix = transform::trsToTransformMatrix(position, glm::radians(rotation), scale);
	}

	void entityHandler::transform(int index){
		entities[index].transform.matrix = transform::trsToTransformMatrix(
			entities[index].transform.position,
			glm::radians(entities[index].transform.rotation),
			entities[index].transform.scale
		);
	}

	void entityHandler::capturePriorTransforms(){
		for (auto& ent : entities){
			ent.transform.lastMatrix = ent.transform.matrix;
		}
	}

	void entityHandler::destroy(){
		entityHandler::entities.clear();
	}

}