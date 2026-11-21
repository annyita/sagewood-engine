#pragma once

//i think actually ill avoid creating the shader in here and just handle it where i envoke draw
#include <render/shader/Shader.h>
#include <render/object/swCube.h>

#include <glm/glm.hpp>

namespace sage {

	// its a utility so ill make it a static class
	class dbgCube{
	public:
		
		static void create(){
			dbgCubeObj.init();
		}

		static void Delete() {
			dbgCubeObj.Delete();
		}

		static void uploadDraw(glm::mat4 transformation) {
			draws.push_back(transformation);
		}

		static void uploadDrawWireFrame(glm::mat4 transformation) {
			drawsWireframe.push_back(transformation);
		}

		static void draw(Shader& shader) {
			for (int i = 0; i < draws.size(); i++){
				shader.setMat4("transformation", draws[i]);
				dbgCubeObj.draw();
			}

			draws.clear();
		}


		static void drawWireframe(Shader& shader, float linewidth) {
			glLineWidth(linewidth);
			glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

			for (int i = 0; i < drawsWireframe.size(); i++) {
				shader.setMat4("transformation", drawsWireframe[i]);
				dbgCubeObj.draw();
			}
			glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
			glLineWidth(1.0f);
			drawsWireframe.clear();
		}

	private:
		inline static std::vector<glm::mat4> draws;
		inline static std::vector<glm::mat4> drawsWireframe;

		inline static Cube dbgCubeObj;
	};

	//Cube dbgCube::dbgCubeObj;
	//std::vector<glm::mat4> dbgCube::draws;
	//std::vector<glm::mat4> dbgCube::drawsWireframe;
}