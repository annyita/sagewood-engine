#include "Mesh.h"
#include <util/UUID.h>

namespace sage {
    Mesh::Mesh(Builder& builder){
        create(builder);
    }

    Mesh::~Mesh(){
        Delete();
    }


    void Mesh::create(Builder& builder) {
        meshUUID = UUID::returnHandle();
        // err checking
        if (builder.vertices.empty()) std::cout << "mesh.cpp Vertices are empty" << std::endl;
        if (builder.indices.empty()) std::cout << "mesh.cpp indices are empty" << std::endl;
        //if (textures.empty()) std::cout << "mesh.cpp textures are empty" << std::endl;

        if (builder.vertices.empty() && builder.indices.empty()) {
            std::cout << "mesh.cpp vertices are empty" << std::endl;
            return; // avoid passing on cause will cause issues
        }

        this->builder.vertices = builder.vertices;
        this->builder.indices  = builder.indices;
        this->builder.textures = builder.textures;



        for (auto& textures : this->builder.textures) {
            if (textures->fetchType() == "texture_emission") {
                emissionPower = textures->factor;
            }
        }

        setupMesh();
    }

    
    void Mesh::bindMaterial(Shader& shader) {

        shader.setFloat("emissionPowerFactor", emissionPower);

        for (unsigned int i = 0; i < builder.textures.size(); i++) {
            shader.setHandleui64ARB(builder.textures[i]->fetchType().c_str(), builder.textures[i]->fetchTextureHandle());
        }
    }

    //Shader& shader
    void Mesh::draw() {
        //if (culled) { culled = false; return; }

        //shader.Activate();
        VAO.Bind();

        // bind material
        //bindMaterial(shader);

        //glEnable(GL_BLEND);
        //glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
        //glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        nEBO.Bind();

        glDrawElements(GL_TRIANGLES, builder.indices.size(), GL_UNSIGNED_INT, 0);

        //glDisable(GL_BLEND);

        //glBindTexture(GL_TEXTURE_2D, 0);
        VAO.Unbind();
    }

    void Mesh::setupMesh() {
        VAO.generateVAO();
        VAO.Bind();

        nVBO.generateVBO(builder.vertices.data(), builder.vertices.size() * sizeof(Vertex));
        //nVBO.generateVBO(builder.vertices); exactly the same as the commented out line, i just did this because, the embeded vertex struct one kinda is bad for having different vertex structs

        const size_t stride = sizeof(Vertex);

        // first is slot then how many varables, these are all vec3 and 2
        VAO.LinkAttrib(nVBO, 0, 3, GL_FLOAT, GL_FALSE, stride, (void*)offsetof(Vertex, position));
        VAO.LinkAttrib(nVBO, 1, 3, GL_FLOAT, GL_FALSE, stride, (void*)offsetof(Vertex, normal));
        //VAO.LinkAttrib(nVBO, 2, 3, GL_FLOAT, GL_FALSE, stride, (void*)offsetof(Vertex, color));
        VAO.LinkAttrib(nVBO, 3, 2, GL_FLOAT, GL_FALSE, stride, (void*)offsetof(Vertex, uv));
        VAO.LinkAttrib(nVBO, 4, 3, GL_FLOAT, GL_FALSE, stride, (void*)offsetof(Vertex, tangent));
        VAO.LinkAttrib(nVBO, 5, 3, GL_FLOAT, GL_FALSE, stride, (void*)offsetof(Vertex, biTangent));
        if (HasBones) {
            VAO.LinkAttribI(nVBO, 6, 4, GL_INT, stride, (void*)offsetof(Vertex, m_BoneIDs));
            VAO.LinkAttrib(nVBO, 7, 4, GL_FLOAT, GL_FALSE, stride, (void*)offsetof(Vertex, m_Weights));
        }

        nEBO.generateEBO(builder.indices);

        VAO.Unbind();
        nVBO.Unbind();
        nEBO.Unbind();
    }

    void Mesh::Delete() {
        VAO.Delete();
        nVBO.Delete();
        nEBO.Delete();

        
        //for (size_t i = 0; i < textures.size(); i++) {
        //    textures[i].Delete();
        //}
        builder.textures.clear();
        

        builder.vertices.clear();
        builder.indices.clear();

    }
}