#include "Shader.h"

#include<fstream>
#include<iostream>

#define doCustomParser 0

#include<soyszala/glsl_include.hpp>

namespace sage {

    std::string get_file_contents(const char* filename) {
        #if doCustomParser 1
        std::ifstream in(filename, std::ios::binary);
        if (in) {
            std::string contents;
            in.seekg(0, std::ios::end);
            contents.resize(in.tellg());
            in.seekg(0, std::ios::beg);
            in.read(&contents[0], contents.size());
            in.close();

            // Check for BOM and remove it if present
            const std::string BOM = "\xEF\xBB\xBF";
            if (contents.compare(0, BOM.size(), BOM) == 0) {
                contents.erase(0, BOM.size());
            }

            return contents;
        }
        std::cout << "Failed to open file: " << std::string(filename) << std::endl;

        return std::string();

        #else

        glsl_include::ShaderLoader Loader("#include");
        return Loader.load_shader(filename);
        #endif
    }

    bool setDefine(std::string& contents, std::string& name, std::string& value) {
        std::string target = "#define " + name;
        size_t pos = 0;

        while ((pos = contents.find(target, pos)) != std::string::npos){
            size_t afterName = pos + target.length();

            if (afterName >= contents.length() || std::isspace(static_cast<unsigned char>(contents[afterName]))) {
                size_t lineEnd = contents.find('\n', afterName);
                if (lineEnd == std::string::npos) lineEnd = contents.length();
                if (lineEnd > pos && contents[lineEnd - 1] == '\r') lineEnd--;

                contents.replace(pos, lineEnd - pos, "#define " + name + " " + value);
                return true;
            }
        }

        return false;
    }

    Shader::Shader(){
    
    }

    Shader::~Shader(){
        Delete();
    }

    // no path supported for now cause im not dealing with that for now
    void Shader::LoadShader(const char* vertexFile, const char* fragmentFile, std::vector<shaderDefineArgument> vertexPermutations, std::vector<shaderDefineArgument> fragmentPermutations){

        std::string vertexCode   = get_file_contents(vertexFile);
        std::string fragmentCode = get_file_contents(fragmentFile);

        for (size_t i = 0; i < vertexPermutations.size(); i++)
            setDefine(vertexCode, vertexPermutations[i].name, vertexPermutations[i].value);
        for (size_t i = 0; i < fragmentPermutations.size(); i++)
            setDefine(fragmentCode, fragmentPermutations[i].name, fragmentPermutations[i].value);

        const char* vertexSource = vertexCode.c_str();
        const char* fragmentSource = fragmentCode.c_str();

        //create shaders
        GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
        GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);

        //feed vert shader data at line 5
        glShaderSource(vertexShader, 1, &vertexSource, NULL);
        //compile into machine code
        glCompileShader(vertexShader);
        //error checking
        compileErrors(vertexShader, "VERTEX", vertexFile);

        //feed vert shader data at line 5
        glShaderSource(fragmentShader, 1, &fragmentSource, NULL);
        //compile into machine code
        glCompileShader(fragmentShader);
        //error checking
        compileErrors(fragmentShader, "FRAGMENT", fragmentFile);
        //}
        //wrap then into shader 
        //create shader program
        ID = glCreateProgram();
        //attach vert shader and frag shader
        glAttachShader(ID, vertexShader);
        glAttachShader(ID, fragmentShader);
        //wrap
        glLinkProgram(ID);
        //error checking
        compileErrors(ID, "PROGRAM");

        //delete shaders because its already in the program
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
    }

    void Shader::LoadShaderGeom(const char* vertexFile, const char* fragmentFile, const char* geometryFile,
        std::vector<shaderDefineArgument> vertexPermutations, std::vector<shaderDefineArgument> fragmentPermutations, std::vector<shaderDefineArgument> geometryPermutations){

        std::string vertexCode   = get_file_contents(vertexFile);
        std::string fragmentCode = get_file_contents(fragmentFile);
        std::string geometryCode = get_file_contents(geometryFile);

        for (size_t i = 0; i < vertexPermutations.size(); i++)
            setDefine(vertexCode, vertexPermutations[i].name, vertexPermutations[i].value);
        for (size_t i = 0; i < fragmentPermutations.size(); i++)
            setDefine(fragmentCode, fragmentPermutations[i].name, fragmentPermutations[i].value);
        for (size_t i = 0; i < geometryPermutations.size(); i++)
            setDefine(geometryCode, geometryPermutations[i].name, geometryPermutations[i].value);

        const char* vertexSource   = vertexCode.c_str();
        const char* fragmentSource = fragmentCode.c_str();
        const char* geometrySource = geometryCode.c_str();

        //create shaders
        GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
        GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
        GLuint geometryShader = glCreateShader(GL_GEOMETRY_SHADER);

        //feed vert shader data at line 5
        glShaderSource(vertexShader, 1, &vertexSource, NULL);
        //compile into machine code
        glCompileShader(vertexShader);
        //error checking
        compileErrors(vertexShader, "VERTEX", vertexFile);

        //feed vert shader data at line 5
        glShaderSource(fragmentShader, 1, &fragmentSource, NULL);
        //compile into machine code
        glCompileShader(fragmentShader);
        //error checking
        compileErrors(fragmentShader, "FRAGMENT", fragmentFile);

        //feed vert shader data at line 5
        glShaderSource(geometryShader, 1, &geometrySource, NULL);
        //compile into machine code
        glCompileShader(geometryShader);
        //error checking
        compileErrors(geometryShader, "GEOMETRY", geometryFile);

        //wrap then into shader 
        //create shader program
        ID = glCreateProgram();
        //attach vert shader and frag shader
        glAttachShader(ID, vertexShader);
        glAttachShader(ID, fragmentShader);
        glAttachShader(ID, geometryShader);
        //wrap
        glLinkProgram(ID);
        //error checking
        compileErrors(ID, "PROGRAM");

        //delete shaders because its already in the program
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        glDeleteShader(geometryShader);
    }

    void Shader::LoadComputeShader(const char* computeFile, std::vector<shaderDefineArgument> computePermutations){
        std::string computeCode = get_file_contents(computeFile);
        for (size_t i = 0; i < computePermutations.size(); i++)
            setDefine(computeCode, computePermutations[i].name, computePermutations[i].value);

        const char*  computeSource = computeCode.c_str();

        GLuint computeShader = glCreateShader(GL_COMPUTE_SHADER);

        glShaderSource(computeShader, 1, &computeSource, NULL);
        glCompileShader(computeShader);
        compileErrors(computeShader, "COMPUTE", computeFile);

        ID = glCreateProgram();
        glAttachShader(ID, computeShader);
        glLinkProgram(ID);
        compileErrors(ID, "PROGRAM");

        glDeleteShader(computeShader);
    }

    void Shader::LoadShader(const char* vertexFile, const char* fragmentFile) {
        std::string vertexCode = get_file_contents(vertexFile);
        std::string fragmentCode = get_file_contents(fragmentFile);

        const char* vertexSource   = vertexCode.c_str();
        const char* fragmentSource = fragmentCode.c_str();

        //create shaders
        GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
        GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);

        //feed vert shader data at line 5
        glShaderSource(vertexShader, 1, &vertexSource, NULL);
        //compile into machine code
        glCompileShader(vertexShader);
        //error checking
        compileErrors(vertexShader, "VERTEX", vertexFile);

        //feed vert shader data at line 5
        glShaderSource(fragmentShader, 1, &fragmentSource, NULL);
        //compile into machine code
        glCompileShader(fragmentShader);
        //error checking
        compileErrors(fragmentShader, "FRAGMENT", fragmentFile);
        //}
        //wrap then into shader 
        //create shader program
        ID = glCreateProgram(); //ep2
        //attach vert shader and frag shader
        glAttachShader(ID, vertexShader); //ep2
        glAttachShader(ID, fragmentShader);//ep2
        //wrap
        glLinkProgram(ID);//ep2
        //error checking
        compileErrors(ID, "PROGRAM");

        //delete shaders because its already in the program
        glDeleteShader(vertexShader);//ep2
        glDeleteShader(fragmentShader);//ep2
    }

    void Shader::LoadShaderGeom(const char* vertexFile, const char* fragmentFile, const char* geometryFile){
        std::string vertexCode = get_file_contents(vertexFile);
        std::string fragmentCode = get_file_contents(fragmentFile);
        std::string geometryCode = get_file_contents(geometryFile);

        const char* vertexSource = vertexCode.c_str();
        const char* fragmentSource = fragmentCode.c_str();
        const char* geometrySource = geometryCode.c_str();

        //create shaders
        GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
        GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
        GLuint geometryShader = glCreateShader(GL_GEOMETRY_SHADER);

        //feed vert shader data at line 5
        glShaderSource(vertexShader, 1, &vertexSource, NULL);
        //compile into machine code
        glCompileShader(vertexShader);
        //error checking
        compileErrors(vertexShader, "VERTEX", vertexFile);

        //feed vert shader data at line 5
        glShaderSource(fragmentShader, 1, &fragmentSource, NULL);
        //compile into machine code
        glCompileShader(fragmentShader);
        //error checking
        compileErrors(fragmentShader, "FRAGMENT", fragmentFile);

        //feed vert shader data at line 5
        glShaderSource(geometryShader, 1, &geometrySource, NULL);
        //compile into machine code
        glCompileShader(geometryShader);
        //error checking
        compileErrors(geometryShader, "GEOMETRY", geometryFile);

        //wrap then into shader 
        //create shader program
        ID = glCreateProgram(); //ep2
        //attach vert shader and frag shader
        glAttachShader(ID, vertexShader);
        glAttachShader(ID, fragmentShader);
        glAttachShader(ID, geometryShader);
        //wrap
        glLinkProgram(ID);//ep2
        //error checking
        compileErrors(ID, "PROGRAM");

        //delete shaders because its already in the program
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        glDeleteShader(geometryShader);
    }

    void Shader::LoadComputeShader(const char* computeFile) {
        std::string computeCode = get_file_contents(computeFile);

        const char* computeSource = computeCode.c_str();
        GLuint computeShader = glCreateShader(GL_COMPUTE_SHADER);

        glShaderSource(computeShader, 1, &computeSource, NULL);
        glCompileShader(computeShader);
        compileErrors(computeShader, "COMPUTE", computeFile);

        ID = glCreateProgram();
        glAttachShader(ID, computeShader);
        glLinkProgram(ID);
        compileErrors(ID, "PROGRAM");

        glDeleteShader(computeShader);
    }

    void Shader::LoadShaderSpirv(const char* vertexFile, const char* fragmentFile){
         std::string vertexCode; std::string fragmentCode;
         const void* vertexBinaryPtr = nullptr;
         const void* fragmentBinaryPtr = nullptr;
         size_t vertexSize = 0;
         size_t fragmentSize = 0;

         vertexCode = get_file_contents(vertexFile);
         fragmentCode = get_file_contents(fragmentFile);
         vertexBinaryPtr = vertexCode.data();
         fragmentBinaryPtr = fragmentCode.data();
         vertexSize = vertexCode.size();
         fragmentSize = fragmentCode.size();

         //create shaders
         GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
         GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);

         glShaderBinary(1, &vertexShader, GL_SHADER_BINARY_FORMAT_SPIR_V_ARB, vertexBinaryPtr, (GLsizei)vertexSize);
         glShaderBinary(1, &fragmentShader, GL_SHADER_BINARY_FORMAT_SPIR_V_ARB, fragmentBinaryPtr, (GLsizei)fragmentSize);

         glSpecializeShader(vertexShader, "main", 0, nullptr, nullptr);
         glSpecializeShader(fragmentShader, "main", 0, nullptr, nullptr);
         compileErrors(vertexShader, "VERTEX");
         compileErrors(fragmentShader, "FRAGMENT");
        //}
        //wrap then into shader 
        //create shader program
        ID = glCreateProgram(); //ep2
        //attach vert shader and frag shader
        glAttachShader(ID, vertexShader); //ep2
        glAttachShader(ID, fragmentShader);//ep2
        //wrap
        glLinkProgram(ID);//ep2
        //error checking
        compileErrors(ID, "PROGRAM");

        //delete shaders because its already in the program
        glDeleteShader(vertexShader);//ep2
        glDeleteShader(fragmentShader);//ep2
    }

    void Shader::LoadShaderGeomSpirv(const char* vertexFile, const char* fragmentFile, const char* geometryFile){
        std::string vertexCode; std::string fragmentCode; std::string geometryCode;
        const void* vertexBinaryPtr = nullptr;
        const void* fragmentBinaryPtr = nullptr;
        const void* geometryBinaryPtr = nullptr;
        size_t vertexSize = 0;
        size_t fragmentSize = 0;
        size_t geometrySize = 0;

        vertexCode = get_file_contents(vertexFile);
        fragmentCode = get_file_contents(fragmentFile);
        geometryCode = get_file_contents(geometryFile);
        vertexBinaryPtr = vertexCode.data();
        fragmentBinaryPtr = fragmentCode.data();
        geometryBinaryPtr = geometryCode.data();
        vertexSize = vertexCode.size();
        fragmentSize = fragmentCode.size();
        geometrySize = geometryCode.size();

        //create shaders
        GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
        GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
        GLuint geometryShader = glCreateShader(GL_GEOMETRY_SHADER);

        glShaderBinary(1, &vertexShader, GL_SHADER_BINARY_FORMAT_SPIR_V_ARB, vertexBinaryPtr, (GLsizei)vertexSize);
        glShaderBinary(1, &fragmentShader, GL_SHADER_BINARY_FORMAT_SPIR_V_ARB, fragmentBinaryPtr, (GLsizei)fragmentSize);
        glShaderBinary(1, &geometryShader, GL_SHADER_BINARY_FORMAT_SPIR_V_ARB, geometryBinaryPtr, (GLsizei)geometrySize);

        glSpecializeShader(vertexShader, "main", 0, nullptr, nullptr);
        glSpecializeShader(fragmentShader, "main", 0, nullptr, nullptr);
        glSpecializeShader(geometryShader, "main", 0, nullptr, nullptr);
        compileErrors(vertexShader, "VERTEX");
        compileErrors(fragmentShader, "FRAGMENT");
        compileErrors(geometryShader, "GEOMETRY");

        //wrap then into shader 
        //create shader program
        ID = glCreateProgram(); //ep2
        //attach vert shader and frag shader
        glAttachShader(ID, vertexShader);
        glAttachShader(ID, fragmentShader);
        glAttachShader(ID, geometryShader);
        //wrap
        glLinkProgram(ID);//ep2
        //error checking
        compileErrors(ID, "PROGRAM");

        //delete shaders because its already in the program
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        glDeleteShader(geometryShader);

    }

    void Shader::LoadComputeShaderSpirv(const char* computeFile){
        std::string computeCode;
        const void* computeBinaryPtr = nullptr;
        size_t computeSize = 0;

        computeCode = get_file_contents(computeFile);
        computeBinaryPtr = computeCode.data();
        computeSize = computeCode.size();

        GLuint computeShader = glCreateShader(GL_COMPUTE_SHADER);
        
        glShaderBinary(1, &computeShader, GL_SHADER_BINARY_FORMAT_SPIR_V_ARB, computeBinaryPtr, (GLsizei)computeSize);

        glSpecializeShader(computeShader, "main", 0, nullptr, nullptr);
        compileErrors(computeShader, "COMPUTE");

        ID = glCreateProgram();
        glAttachShader(ID, computeShader);
        glLinkProgram(ID);
        compileErrors(ID, "PROGRAM");

        glDeleteShader(computeShader);
    }

    void Shader::Activate() {
        glUseProgram(ID);
    }
    // just making a seperate function for compute shaders to skip a if check
    void Shader::ActivateCompute(int x, int y, int z) {
        glUseProgram(ID);
        // Dispatch the compute shader with the specified work group size
        glDispatchCompute(x, y, z);
        glMemoryBarrier(GL_ALL_BARRIER_BITS);
    }

    void Shader::Delete() {
        glDeleteProgram(ID);
        ID = 0;
    }

    void Shader::compileErrors(GLuint shaderID, const char* type) {
        GLint hasCompiled;
        char infoLog[1024];
        if (strcmp(type, "PROGRAM") != 0) {
            glGetShaderiv(shaderID, GL_COMPILE_STATUS, &hasCompiled);
            if (hasCompiled == GL_FALSE) {
                glGetShaderInfoLog(shaderID, 1024, NULL, infoLog);
                std::cerr << "SHADER_COMPILATION_ERROR for: " << type << "\n" << infoLog << std::endl;
            }
        }
        else {
            glGetProgramiv(shaderID, GL_LINK_STATUS, &hasCompiled);
            if (hasCompiled == GL_FALSE) {
                glGetProgramInfoLog(shaderID, 1024, NULL, infoLog);
                std::cerr << "SHADER_LINKING_ERROR for: " << type << "\n" << infoLog << std::endl;
            }
        }
    }

        void Shader::compileErrors(GLuint shaderID, const char* type, const char* path) {
            GLint hasCompiled;
            char infoLog[1024];
            if (strcmp(type, "PROGRAM") != 0) {
                glGetShaderiv(shaderID, GL_COMPILE_STATUS, &hasCompiled);
                if (hasCompiled == GL_FALSE) {
                    glGetShaderInfoLog(shaderID, 1024, NULL, infoLog);
                    std::cerr << "SHADER_COMPILATION_ERROR for: " << type << "\n" << "path: " << path << "\n" << infoLog << std::endl;
                }
            }
            else {
                glGetProgramiv(shaderID, GL_LINK_STATUS, &hasCompiled);
                if (hasCompiled == GL_FALSE) {
                    glGetProgramInfoLog(shaderID, 1024, NULL, infoLog);
                    std::cerr << "SHADER_LINKING_ERROR for: " << type << "\n" << "path: " << path << "\n" << infoLog << std::endl;
                }
            }
        }

}