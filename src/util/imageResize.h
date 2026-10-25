#pragma once

#include <glad/gl.h>
#include <GLFW/glfw3.h>
//#include <glad/gl.h>

namespace sage {

    class imageResize {
    public:
        static void resize2D(unsigned char*& ibytes, int& iwidthImg, int& iheightImg, int& inumColCh, unsigned char*& obytes, int& owidthImg, int& oheightImg);

    private:
    };
}