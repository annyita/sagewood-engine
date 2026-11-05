
#include <glm/glm.hpp>

namespace sage {

	class dynamics{
	public:

		struct physicsDynamicsComponent{
            float mass = 1.0f;
            float bounciness = 0.5f;
            // current motion
            glm::vec3 velocity = glm::vec3(0.0f);
            // applied motion
            glm::vec3 force = glm::vec3(0.0f);

            // flags
            bool doesGravity = false;
            bool simulated = false;
		};

        static void updateComponent(physicsDynamicsComponent& component, glm::vec3& position, glm::vec3 gravity, float deltatime);


	private:

	};

}