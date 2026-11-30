#pragma once

#include <core/swGL.h>
#include<string>
#include <glm/fwd.hpp>
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/gtc/type_ptr.hpp>
//#include <utils/timeUtil.h>
#include <vector>


namespace sage {

	std::string get_file_contents(const char* filename);
	std::string get_file_contents_include(const char* filename);
	bool setDefine(std::string& contents, std::string& name, std::string& value);

	struct shaderDefineArgument {
		std::string name;
		std::string value;
	};

	class Shader {
	public:
		Shader();
		~Shader();

		Shader(const Shader&) = delete;
		Shader& operator=(const Shader&) = delete;

		void LoadShader(const char* vertexFile, const char* fragmentFile,
			std::vector<shaderDefineArgument> vertexPermutations, 
			std::vector<shaderDefineArgument> fragmentPermutations
		);

		void LoadShaderGeom(const char* vertexFile, const char* fragmentFile, const char* geometryFile,
			std::vector<shaderDefineArgument> vertexPermutations,
			std::vector<shaderDefineArgument> fragmentPermutations,
			std::vector<shaderDefineArgument> geometryPermutations
		);

		void LoadComputeShader(const char* computeFile, std::vector<shaderDefineArgument> computePermutations);

		void LoadShader(const char* vertexFile, const char* fragmentFile);
		void LoadShaderGeom(const char* vertexFile, const char* fragmentFile, const char* geometryFile);
		void LoadComputeShader(const char* computeFile);

		void LoadShaderSpirv(const char* vertexFile, const char* fragmentFile);
		void LoadShaderGeomSpirv(const char* vertexFile, const char* fragmentFile, const char* geometryFile);
		void LoadComputeShaderSpirv(const char* computeFile);

		void Activate();
		void ActivateCompute(int x, int y, int z);
		void Delete();

		GLuint getID() const { return ID; };

	private:
		GLuint ID = 0;
		void compileErrors(GLuint shader, const char* type);
		void compileErrors(GLuint shader, const char* type, const char* path);

	public:
		const void setInt(const char* uniform, int uniforIint) { glUniform1i(glGetUniformLocation(ID, uniform), uniforIint); }
		const void setInt(int slot, int uniforIint) { glUniform1i(slot, uniforIint); }
		const void setIvec2(const char* uniform, int uniforIint1, int uniforIint2) { glUniform2i(glGetUniformLocation(ID, uniform), uniforIint1, uniforIint2); }
		const void setIvec2(int slot, int uniforIint1, int uniforIint2) { glUniform2i(slot, uniforIint1, uniforIint2); }
		const void setIvec3(const char* uniform, int uniforIint1, int uniforIint2, int uniforIint3) { glUniform3i(glGetUniformLocation(ID, uniform), uniforIint1, uniforIint2, uniforIint3); }
		const void setIvec3(int slot, int uniforIint1, int uniforIint2, int uniforIint3) { glUniform3i(slot, uniforIint1, uniforIint2, uniforIint3); }
		const void setIvec4(const char* uniform, int uniforIint1, int uniforIint2, int uniforIint3, int uniforIint4) { glUniform4i(glGetUniformLocation(ID, uniform), uniforIint1, uniforIint2, uniforIint3, uniforIint4); }
		const void setIvec4(int slot, int uniforIint1, int uniforIint2, int uniforIint3, int uniforIint4) { glUniform4i(slot, uniforIint1, uniforIint2, uniforIint3, uniforIint4); }
		const void setIntVector(const char* uniform, GLsizei count, const GLint* value) { glUniform1iv(glGetUniformLocation(ID, uniform), count, value); }
		const void setIntVector(int slot, GLsizei count, const GLint* value) { glUniform1iv(slot, count, value); }
		const void setFloat(const char* uniform, GLfloat uniFloat) { glUniform1f(glGetUniformLocation(ID, uniform), uniFloat); }
		const void setFloat(int slot, GLfloat uniFloat) { glUniform1f(slot, uniFloat); }
		const void setVec2(const char* uniform, glm::vec2 vector2) { glUniform2f(glGetUniformLocation(ID, uniform), vector2.x, vector2.y); }
		const void setVec2(int slot, glm::vec2 vector2) { glUniform2f(slot, vector2.x, vector2.y); }
		const void setVec3(const char* uniform, glm::vec3 vector3) { glUniform3f(glGetUniformLocation(ID, uniform), vector3.x, vector3.y, vector3.z); }
		const void setVec3(int slot, glm::vec3 vector3) { glUniform3f(slot, vector3.x, vector3.y, vector3.z); }
		const void setVec4(const char* uniform, glm::vec4 vector4) { glUniform4f(glGetUniformLocation(ID, uniform), vector4.x, vector4.y, vector4.z, vector4.w); }
		const void setVec4(int slot, glm::vec4 vector4) { glUniform4f(slot, vector4.x, vector4.y, vector4.z, vector4.w); }
		const void setFloatVector(const char* uniform, GLsizei count, const GLfloat* value) { glUniform1fv(glGetUniformLocation(ID, uniform), count, value); }
		const void setFloatVector(int slot, GLsizei count, const GLfloat* value) { glUniform1fv(slot, count, value); }
		const void setVec2Vector(const char* uniform, GLsizei count, const GLfloat* value) { glUniform2fv(glGetUniformLocation(ID, uniform), count, value); }
		const void setVec2Vector(int slot, GLsizei count, const GLfloat* value) { glUniform2fv(slot, count, value); }
		const void setVec3Vector(const char* uniform, GLsizei count, const GLfloat* value) { glUniform3fv(glGetUniformLocation(ID, uniform), count, value); }
		const void setVec3Vector(int slot, GLsizei count, const GLfloat* value) { glUniform3fv(slot, count, value); }
		const void setVec4Vector(const char* uniform, GLsizei count, const GLfloat* value) { glUniform4fv(glGetUniformLocation(ID, uniform), count, value); }
		const void setVec4Vector(int slot, GLsizei count, const GLfloat* value) { glUniform4fv(slot, count, value); }
		const void setMat3(const char* uniform, glm::mat3 uniformMat3) { glUniformMatrix3fv(glGetUniformLocation(ID, uniform), 1, GL_FALSE, glm::value_ptr(uniformMat3)); }
		const void setMat3(int slot, glm::mat3 uniformMat3) { glUniformMatrix3fv(slot, 1, GL_FALSE, glm::value_ptr(uniformMat3)); }
		const void setMat4(const char* uniform, glm::mat4 uniformMat4) { glUniformMatrix4fv(glGetUniformLocation(ID, uniform), 1, GL_FALSE, glm::value_ptr(uniformMat4)); }
		const void setMat4(int slot, glm::mat4 uniformMat4) { glUniformMatrix4fv(slot, 1, GL_FALSE, glm::value_ptr(uniformMat4)); }
		const void setBool(const char* uniform, bool uniformBool) { glUniform1i(glGetUniformLocation(ID, uniform), uniformBool ? 1 : 0); }
		const void setBool(int slot, bool uniformBool) { glUniform1i(slot, uniformBool ? 1 : 0); }
		const void setHandleui64ARB(const char* uniform, GLuint64 handle) { glUniformHandleui64ARB(glGetUniformLocation(ID, uniform), handle); }
		const void setHandleui64ARB(int slot, GLuint64 handle) { glUniformHandleui64ARB(slot, handle); }

		//void setTimeVariables(){// make slot version
		//	setFloat("time", TimeUtil::time);
		//	setFloat("priorTime", TimeUtil::priorTime);
		//	setFloat("deltatime", TimeUtil::deltatime);
		//	setInt("frame", TimeUtil::frame);
		//}

		const void setTexture3D(const char* uniform, int slot, GLuint TID) {
			glActiveTexture(GL_TEXTURE0 + slot);
			glBindTexture(GL_TEXTURE_3D, TID);
			glUniform1i(glGetUniformLocation(ID, uniform), slot);
		}
		const void setTexture3D(int slot, GLuint ID) {
			glActiveTexture(GL_TEXTURE0 + slot);
			glBindTexture(GL_TEXTURE_3D, ID);
			glUniform1i(slot, slot);
		}
		const void setTexture2D(const char* uniform, int slot, GLuint TID) {
			glActiveTexture(GL_TEXTURE0 + slot);
			glBindTexture(GL_TEXTURE_2D, TID);
			glUniform1i(glGetUniformLocation(ID, uniform), slot);
		}
		const void setTexture2D(int slot, GLuint TID) {
			glActiveTexture(GL_TEXTURE0 + slot);
			glBindTexture(GL_TEXTURE_2D, TID);
			glUniform1i(slot, slot);
		}
		const void setCubeMap(const char* uniform, int slot, GLuint TID) {
			glActiveTexture(GL_TEXTURE0 + slot);
			glBindTexture(GL_TEXTURE_CUBE_MAP, TID);
			glUniform1i(glGetUniformLocation(ID, uniform), slot);
		}
		const void setCubeMap(int slot, GLuint TID) {
			glActiveTexture(GL_TEXTURE0 + slot);
			glBindTexture(GL_TEXTURE_CUBE_MAP, TID);
			glUniform1i(slot, slot);
		}

	};
}