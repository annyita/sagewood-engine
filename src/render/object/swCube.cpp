#include "swCube.h"
#include <util/swMath.h>

namespace sage {

	Cube::Cube(){
		//init();
	}

	Cube::Cube(cubeArgument argument){
		this->argument = argument;
		init();
	}

	Cube::~Cube(){
		Delete();
	}

	void Cube::draw(){
		nVAO.Bind();
		nEBO.Bind();

		// should be 36 indices cause 6*6
		glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
		nVAO.Unbind();
	}

	void Cube::init(){

		struct cubeVertex {
			glm::vec3 position;
			glm::vec2 uv;
			uint8_t normalIndex;
		};

		glm::vec3 minExt(0.0);
		glm::vec3 maxExt(1.0);
		swMath::calculateMinMax(argument.position, argument.extents * 0.5f, minExt, maxExt);

		//-
		float x0 = minExt.x;
		float y0 = minExt.y;
		float z0 = minExt.z;
		// +
		float x1 = maxExt.x;
		float y1 = maxExt.y;
		float z1 = maxExt.z;

		// default uvs
		//{ 0.0f, 0.0f }
		//{ 1.0f, 0.0f }
		//{ 1.0f, 1.0f }
		//{ 0.0f, 1.0f }
		
		// just gonna reuse normal index lut for memory savings
		// future me if you have issues remember to reorder the luts you copy from vxRaster.vert
		std::vector<cubeVertex> vertices = {
			// front
			{ { x0, y0, z1 }, { argument.frontUV.min.x, argument.frontUV.min.y }, {0} },
			{ { x1, y0, z1 }, { argument.frontUV.max.x, argument.frontUV.min.y }, {0} },
			{ { x1, y1, z1 }, { argument.frontUV.max.x, argument.frontUV.max.y }, {0} },
			{ { x0, y1, z1 }, { argument.frontUV.min.x, argument.frontUV.max.y }, {0} },
			// back
			{ { x1, y0, z0 }, { argument.backUV.min.x, argument.backUV.min.y }, {1} },
			{ { x0, y0, z0 }, { argument.backUV.max.x, argument.backUV.min.y }, {1} },
			{ { x0, y1, z0 }, { argument.backUV.max.x, argument.backUV.max.y }, {1} },
			{ { x1, y1, z0 }, { argument.backUV.min.x, argument.backUV.max.y }, {1} },
			// left
			{ { x0, y0, z0 }, { argument.leftUV.min.x, argument.leftUV.min.y }, {2} },
			{ { x0, y0, z1 }, { argument.leftUV.max.x, argument.leftUV.min.y }, {2} },
			{ { x0, y1, z1 }, { argument.leftUV.max.x, argument.leftUV.max.y }, {2} },
			{ { x0, y1, z0 }, { argument.leftUV.min.x, argument.leftUV.max.y }, {2} },
			// right
			{ { x1, y0, z1 }, { argument.rightUV.min.x, argument.rightUV.min.y }, {3} },
			{ { x1, y0, z0 }, { argument.rightUV.max.x, argument.rightUV.min.y }, {3} },
			{ { x1, y1, z0 }, { argument.rightUV.max.x, argument.rightUV.max.y }, {3} },
			{ { x1, y1, z1 }, { argument.rightUV.min.x, argument.rightUV.max.y }, {3} },
			// bottom
			{ { x0, y0, z0 }, { argument.bottomUV.min.x, argument.bottomUV.min.y }, {4} },
			{ { x1, y0, z0 }, { argument.bottomUV.max.x, argument.bottomUV.min.y }, {4} },
			{ { x1, y0, z1 }, { argument.bottomUV.max.x, argument.bottomUV.max.y }, {4} },
			{ { x0, y0, z1 }, { argument.bottomUV.min.x, argument.bottomUV.max.y }, {4} },
			// top
			{ { x0, y1, z1 }, { argument.topUV.min.x, argument.topUV.min.y }, {5} },
			{ { x1, y1, z1 }, { argument.topUV.max.x, argument.topUV.min.y }, {5} },
			{ { x1, y1, z0 }, { argument.topUV.max.x, argument.topUV.max.y }, {5} },
			{ { x0, y1, z0 }, { argument.topUV.min.x, argument.topUV.max.y }, {5} }
		};
		 
		std::vector<GLuint> indices = {
			// front
			0, 1, 2, 2, 3, 0,
			// back
			4, 5, 6, 6, 7, 4,
			// left
			8, 9, 10, 10, 11, 8,
			// right
			12, 13, 14, 14, 15, 12,
			// bottom
			16, 17, 18, 18, 19, 16,
			// top
			20, 21, 22, 22, 23, 20
		};

		nVAO.generateVAO();
		nVAO.Bind();

		nVBO.generateVBO(vertices.data(), vertices.size() * sizeof(cubeVertex));

		// could be more efficent if we do the lut normal index thing here
		nVAO.LinkAttrib(nVBO, 0, 3, GL_FLOAT, GL_FALSE, sizeof(cubeVertex), (void*)offsetof(cubeVertex, position));
		nVAO.LinkAttrib(nVBO, 1, 2, GL_FLOAT, GL_FALSE, sizeof(cubeVertex), (void*)offsetof(cubeVertex, uv));
		nVAO.LinkAttribI(nVBO, 2, 1, GL_UNSIGNED_BYTE, sizeof(cubeVertex), (void*)offsetof(cubeVertex, normalIndex));

		nEBO.generateEBO(indices);

		nVAO.Unbind();
		nVBO.Unbind();
		nEBO.Unbind();

	}

	void Cube::Delete(){
		nVAO.Delete();
		nVBO.Delete();
		nEBO.Delete();
	}

}