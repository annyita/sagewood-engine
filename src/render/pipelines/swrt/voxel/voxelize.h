#pragma once

#include <render/object/model.h>
#include <render/shader/Shader.h>

#include <glm/glm.hpp>

#include "vxgi.h"

namespace sage {

	class voxelize{
	public:

		static void create() {
			// geom might be nice if i capture by dominant axis, but this does for now
			meshVoxelizationShader.LoadShaderGeom("Asset/Shader/swrt/meshVoxelize.vert", "Asset/Shader/swrt/meshVoxelize.frag", "Asset/Shader/swrt/meshVoxelize.geom");
			mipShader.LoadComputeShader("Asset/Shader/swrt/isotropicMip.comp");

			// generate empty FBO for voxelization
			glGenFramebuffers(1, &voxelizeFBO);
			//glBindFramebuffer(GL_FRAMEBUFFER, voxelizeFBO);
			
			// unbind fbo
			//glBindFramebuffer(GL_FRAMEBUFFER, 0);
		}

		static void destroy() {
			meshVoxelizationShader.Delete();
			mipShader.Delete();

			glDeleteFramebuffers(1, &voxelizeFBO);
			voxelizeFBO = 0;
		}

		static void clearVolume(GLuint vxID, GLenum format, GLenum type) {
			GLfloat clearColour[4] = { 0.0f, 0.0f ,0.0f, 0.0f };
			glClearTexImage(vxID, 0, format, type, clearColour);
		}

		// should fill with voxel area
		static void beginCapture(int width, int height, int msaaSamples) {
			glBindFramebuffer(GL_FRAMEBUFFER, voxelizeFBO);
			glViewport(0, 0, width, height);

			glFramebufferParameteri(GL_FRAMEBUFFER, GL_FRAMEBUFFER_DEFAULT_WIDTH, width);
			glFramebufferParameteri(GL_FRAMEBUFFER, GL_FRAMEBUFFER_DEFAULT_HEIGHT, height);

			if (msaaSamples > 0) {
				glFramebufferParameteri(GL_FRAMEBUFFER, GL_FRAMEBUFFER_DEFAULT_SAMPLES, msaaSamples);
				glEnable(GL_MULTISAMPLE);
			}

			glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
			glDepthMask(GL_FALSE);
			glDisable(GL_DEPTH_TEST);
			glDisable(GL_CULL_FACE);


		}

		static void activateModelShader(glm::vec3 vxPosition, glm::vec3 vxScale, glm::mat4 orthoMatrixX, glm::mat4 orthoMatrixY, glm::mat4 orthoMatrixZ) {
			//, glm::mat4 OrthoMatrix
			meshVoxelizationShader.Activate();
			meshVoxelizationShader.setMat4("orthoMatrixX", orthoMatrixX);
			meshVoxelizationShader.setMat4("orthoMatrixY", orthoMatrixY);
			meshVoxelizationShader.setMat4("orthoMatrixZ", orthoMatrixZ);

			meshVoxelizationShader.setVec3("vxPosition", vxPosition);
			meshVoxelizationShader.setVec3("vxScale", vxScale);


			//meshVoxelizationShader.setVec4("positionScale", vxgi::cascades[0].ps);
		}

		// should fill this with the resolution you had before capturing
		static void endCapture(int width, int height) {
			glViewport(0, 0, width, height);
			glBindFramebuffer(GL_FRAMEBUFFER, 0);

			glDisable(GL_MULTISAMPLE);
			glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
			glDepthMask(GL_TRUE);
			glEnable(GL_DEPTH_TEST);
			glEnable(GL_CULL_FACE);
		}

		static glm::mat4 computeVolumeOrthoMatrixX(glm::vec3 vxPosition, glm::vec3 vxScale) {
			//glm::vec3 halfScale = vxScale;
			glm::vec3 halfScale = vxScale * 0.5f;
			glm::vec3 eye = vxPosition + glm::vec3(halfScale.x, 0.0f, 0.0f);

			glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);
			glm::mat4 orthgonalProjection = glm::ortho(-halfScale.z, halfScale.z, -halfScale.y, halfScale.y, 0.0f, 2.0f * halfScale.x);

			glm::mat4 view = glm::lookAt(eye, vxPosition, up);
			return orthgonalProjection * view;
		}

		static glm::mat4 computeVolumeOrthoMatrixY(glm::vec3 vxPosition, glm::vec3 vxScale) {
			//glm::vec3 halfScale = vxScale;
			glm::vec3 halfScale = vxScale * 0.5f;
			glm::vec3 eye = vxPosition + glm::vec3(0.0f, halfScale.y, 0.0f);

			glm::vec3 up = glm::vec3(0.0f, 0.0f, -1.0f);
			glm::mat4 orthgonalProjection = glm::ortho(-halfScale.x, halfScale.x, -halfScale.z, halfScale.z, 0.0f, 2.0f * halfScale.y);

			glm::mat4 view = glm::lookAt(eye, vxPosition, up);
			return orthgonalProjection * view;
		}

		static glm::mat4 computeVolumeOrthoMatrixZ(glm::vec3 vxPosition, glm::vec3 vxScale) {
			//glm::vec3 halfScale = vxScale;
			glm::vec3 halfScale = vxScale * 0.5f;
			glm::vec3 eye = vxPosition + glm::vec3(0.0f, 0.0f, halfScale.z);

			glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);
			glm::mat4 orthgonalProjection = glm::ortho(-halfScale.x, halfScale.x, -halfScale.y, halfScale.y, 0.0f, 2.0f * halfScale.z);

			glm::mat4 view = glm::lookAt(eye, vxPosition, up);
			return orthgonalProjection * view;
		}

		// im just gonna hardwrite 5 ids for now
		// vx must be rgba8
		static void capture(Model& model, glm::mat4 global, GLuint vxAlbID) {

			// gonna go for regular RGBA, over RGBA16F
			//glBindImageTexture(0, vxID, 0, GL_TRUE, 0, GL_READ_WRITE, GL_RGBA8);

			glBindImageTexture(0, vxAlbID, 0, GL_TRUE, 0, GL_READ_WRITE, GL_RGBA16F); // 

			model.draw(meshVoxelizationShader, global);

			//glMemoryBarrier(GL_TEXTURE_FETCH_BARRIER_BIT | GL_SHADER_IMAGE_ACCESS_BARRIER_BIT | GL_TEXTURE_UPDATE_BARRIER_BIT);
		}

		static void mipVolume(int mipCount, int width, int height, int depth, GLuint vxID) {

			mipShader.Activate();

			glBindTextureUnit(0, vxID);

			for (int lvl = 1; lvl < mipCount; lvl++){
				int nW = std::max(1, width >> lvl);
				int nH = std::max(1, height >> lvl);
				int nD = std::max(1, depth >> lvl);

				mipShader.setInt("mipLvl", lvl - 1);
				 
				glBindImageTexture(1, vxID, lvl, GL_TRUE, 0, GL_WRITE_ONLY, GL_RGBA16F); // GL_RGBA16F GL_RGBA8

				glDispatchCompute((nW + 7) / 8, (nH + 7) / 8, (nD + 7) / 8);
				glMemoryBarrier(GL_TEXTURE_FETCH_BARRIER_BIT | GL_SHADER_IMAGE_ACCESS_BARRIER_BIT | GL_TEXTURE_UPDATE_BARRIER_BIT);
			}

			glBindImageTexture(1, 0, 0, GL_TRUE, 0, GL_WRITE_ONLY, GL_RGBA16F); // GL_RGBA16F GL_RGBA8
		};

	private:

		// empty fbo
		inline static GLuint voxelizeFBO = 0;

		// for meshes
		inline static Shader meshVoxelizationShader;
		inline static Shader mipShader;

	};
}