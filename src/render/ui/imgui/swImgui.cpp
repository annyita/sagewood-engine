#include "swImgui.h"

#include <imgui/imgui.h>

#include <imgui/imgui_impl_glfw.h>
#include <imgui/imgui_impl_opengl3.h>

#include <util/UUID.h>

#include <render/manager/modelManager.h>

namespace sage {

	unsigned int swImGui::vpWidth = 800;
	unsigned int swImGui::vpHeight = 600;
	
	void swImGui::createContext(GLFWwindow* window){
		IMGUI_CHECKVERSION();
		ImGui::CreateContext();
		ImGuiIO& io = ImGui::GetIO(); (void)io;

		io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
		//io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable; // dragging windows outside window << i dont want this
		
		ImGui_ImplGlfw_InitForOpenGL(window, true);
		ImGui_ImplOpenGL3_Init("#version 460");
	}
	
	void swImGui::cleanContext(){
		ImGui_ImplOpenGL3_Shutdown();
		ImGui_ImplGlfw_Shutdown();

		ImGui::DestroyContext();
	}

	void swImGui::startFrame(){
		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplGlfw_NewFrame();
		ImGui::NewFrame();

		ImGui::DockSpaceOverViewport(0, ImGui::GetMainViewport(), ImGuiDockNodeFlags_PassthruCentralNode);
	}

	void swImGui::endFrame(){
		ImGui::Render();
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
	}

	void swImGui::demo(){
		ImGui::Begin("demoWindow");
		ImGui::Text("Hello World");
		ImGui::End();
	}

	void swImGui::drawViewportWindow(Camera& camera, Renderer& mainRenderer){
		ImGui::Begin("Viewport");

		unsigned int ow = vpWidth;
		unsigned int oh = vpHeight;

		vpWidth = static_cast<unsigned int>(ImGui::GetContentRegionAvail().x);
		vpHeight = static_cast<unsigned int>(ImGui::GetContentRegionAvail().y);

		// prevent being 0
		if (vpWidth <= 0 || vpHeight <= 0) {
			vpWidth = 1;
			vpHeight = 1;
		}

		ImGui::Image((ImTextureID)(uintptr_t)mainRenderer.getOutputTexture(), ImVec2(vpWidth, vpHeight), ImVec2(0, 1), ImVec2(1, 0));
		ImGui::End();

		// ill handle the resizing after setting the texture cause there is not much i can do about the redrawing
		if (ow == vpWidth && oh == vpHeight) return;

		if (mainRenderer.doCustomVPScaling) {
			mainRenderer.resize(camera, vpWidth, vpHeight);
		}
	}

	static const char* entTypes[]{"NULL", "MODEL"};
	static char entPathBuffer[512] = "Asset/Model/";
	static char entNameBuffer[512] = "new entity";

	void swImGui::drawHierarchyWindow(const char* sceneName, entityHandler& scene){
		ImGui::Begin(sceneName);

		entityHandler::renderTypes entType = static_cast<entityHandler::renderTypes>(scene.selectedType);

		if (ImGui::Button("create new entity", ImVec2(50.0, 70.0))) {
			entityHandler::entity newEntity;
			newEntity.name = entNameBuffer;
			newEntity.render.renderType = entType;

			if (entType == entityHandler::type_model) {
				newEntity.render.renderid = modelManager::create(entPathBuffer);
			}

			scene.create(std::move(newEntity)); // move reference instead of copying
		}
		ImGui::SameLine();
		ImGui::BeginGroup();
		ImGui::Combo("types", &scene.selectedType, entTypes, IM_ARRAYSIZE(entTypes));
		if (entType == entityHandler::type_model) {
			ImGui::InputText("path", entPathBuffer, IM_ARRAYSIZE(entPathBuffer));
			ImGui::InputText("name", entNameBuffer, IM_ARRAYSIZE(entNameBuffer));
		}
		ImGui::EndGroup();

		int selectedEntityIndex = scene.selectedEntity;
		
		ImGui::Text(("Entities: " + std::to_string(scene.entities.size())).c_str() );

		for (int index = 0; index < scene.entities.size(); index++){
			std::string isSelected = "";
			// if within bounds
			if (selectedEntityIndex > 0 || selectedEntityIndex < scene.entities.size())
				if (index == selectedEntityIndex) isSelected = " - SELECTED";

			entityHandler::entity &ent = scene.entities[index];

			if (ImGui::Button(( ent.name + isSelected + "##DD" + std::to_string(index)).c_str())) {
				scene.selectedEntity = index;
			}

		}

		ImGui::End();
	}

	void swImGui::drawInspectorWindow(const char* sceneName, entityHandler& scene){
		ImGui::Begin(sceneName);

		int selectedEntityIndex = scene.selectedEntity;

		// insure within size
		if (selectedEntityIndex < 0 || selectedEntityIndex > scene.entities.size() || scene.entities.empty()) {
		
			ImGui::End();
			return;
		}
		entityHandler::entity& ent = scene.entities[selectedEntityIndex];

		ImGui::Text(("name: " + ent.name).c_str());
		ImGui::Text(("uuid: " + UUID::UUIDToString(ent.uuid)).c_str());

		if (ImGui::Button("delete")) {
			scene.remove(selectedEntityIndex);
			scene.selectedEntity = selectedEntityIndex - 1;
			ImGui::End();
			return;
		}

		if (ImGui::TreeNode("Transformation")) {
			glm::vec3 np = ent.transform.position;
			glm::vec3 nr = ent.transform.rotation;
			glm::vec3 ns = ent.transform.scale;

			// borrow the fancy drag vec3 off floura soon
			ImGui::DragFloat3("position", &ent.transform.position.x);
			ImGui::DragFloat3("rotation", &ent.transform.rotation.x);
			ImGui::DragFloat3("scale", &ent.transform.scale.x);

			// transform if dirty
			if (np != ent.transform.position ||
				nr != ent.transform.rotation ||
				ns != ent.transform.scale)
				scene.transform(selectedEntityIndex);

			ImGui::TreePop();
		}

		if (ImGui::TreeNode("Rendering")) {
			ImGui::Checkbox("DoRender", &ent.render.doRender);
			ImGui::Checkbox("doCullFace", &ent.render.doCullFace);
			ImGui::TreePop();
		}

		ImGui::End();
	}

	void swImGui::statisticsWindow(float deltatime, float wDeltatime){
		ImGui::Begin("statistics");
		ImGui::Text(("fps: " + std::to_string(1.0f / deltatime) ).c_str());
		ImGui::Text(("lat: " + std::to_string(deltatime * 1000.0f)).c_str());

		if (ImGui::TreeNode("Thread Latency")) {
			ImGui::Text(("Main Thread: " + std::to_string(deltatime * 1000.0f) + " ms").c_str());
			ImGui::Text(("Worker Thread: " + std::to_string(wDeltatime * 1000.0f) + " ms").c_str());
			ImGui::TreePop();// Ends The ImGui Window
		}

		/**/
		static float mainftValues[90] = { 0 }; //stores 90 snapshots of frametime

		static int ftValues_offset = 0;
		mainftValues[ftValues_offset] = deltatime * 1000.0f; // Convert to milliseconds
		ftValues_offset = (ftValues_offset + 1) % IM_ARRAYSIZE(mainftValues);
		std::string frametimes = "main LAT: " + std::to_string(mainftValues[ftValues_offset] = deltatime * 1000.0f) + " ms";

		ImGui::BeginGroup();
		ImGui::TextColored(ImVec4(0, 1, 0, 1), frametimes.c_str());
		ImGui::PlotLines("##MMS", mainftValues, IM_ARRAYSIZE(mainftValues), ftValues_offset, nullptr, 0.0f, 100.0f, ImVec2(300, 90));
		ImGui::EndGroup();
		
		static float workerftValues[90] = { 0 }; //stores 90 snapshots of frametime

		static int workerftValues_offset = 0;
		workerftValues[workerftValues_offset] = wDeltatime * 1000.0f; // Convert to milliseconds
		workerftValues_offset = (workerftValues_offset + 1) % IM_ARRAYSIZE(workerftValues);
		std::string workerframetimes = "worker LAT: " + std::to_string(workerftValues[workerftValues_offset] = wDeltatime * 1000.0f) + " ms";

		ImGui::BeginGroup();
		ImGui::TextColored(ImVec4(0, 1, 0, 1), workerframetimes.c_str());
		ImGui::PlotLines("##WMS", workerftValues, IM_ARRAYSIZE(workerftValues), workerftValues_offset, nullptr, 0.0f, 500.0f, ImVec2(300, 90));
		ImGui::EndGroup();

		ImGui::End();
	}

}