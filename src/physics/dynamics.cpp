#include "dynamics.h"

namespace sage {
    void dynamics::updateComponent(physicsDynamicsComponent& component, glm::vec3& position, glm::vec3 gravity, float deltatime){
        if (component.simulated) {
            if (component.doesGravity) {
                component.force += component.mass * gravity; // applying force
            }

            component.velocity += component.force / component.mass * deltatime;
            position += component.velocity * deltatime;

            component.force = glm::vec3(0.0f); // reset force at end
        }
    }
}