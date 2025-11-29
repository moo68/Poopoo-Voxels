#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <stb_image.h>
#include "texture_manager.h"
#include "chunk.h"
#include "chunk_manager.h"
#include "noise.h"
#include "text_renderer.h"
#include "window.h"
#include "shader.h"
#include <iostream>
#include <vector>
#include <cmath>
#include <chrono>


void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
void processInput(GLFWwindow* window);
//void checkCollisions(ChunkManager& chunkManager);
//glm::vec3 getVelocity();


bool isWireframe = false;
// Camera
glm::vec3 cameraPosition = glm::vec3(0.0f, 35.0f, 3.0f);
glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);
bool firstMouse = true;
float yaw   = -90.0f;
float pitch =  0.0f;
float lastX =  800.0f / 2.0;
float lastY =  600.0 / 2.0;
float fov   =  45.0f;
// Timing
float deltaTime = 0.0f;	
float lastFrame = 0.0f;

float initialXPos = cameraPosition.x;
float initialYPos = cameraPosition.y;
float initialZPos = cameraPosition.z;

int main()
{
    // Initialize GLFW
    glfwInit();
    if (!glfwInit())
    {
        std::cerr << "ERROR! GLFW FAILED TO INITIALIZE!" << std::endl;
        return -1;
    }

    // OpenGL 4.6
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    // Request a 24-bit depth buffer
    glfwWindowHint(GLFW_DEPTH_BITS, 24);

    // Create a fullscreen window named Poopoo Voxels
    Window window("Poopoo Voxels");

    // Make that window the current context
    glfwMakeContextCurrent(window.getWindow());

    // Set window size callback function
    glfwSetFramebufferSizeCallback(window.getWindow(), framebuffer_size_callback);

    // Use the mouse for input
    // The cursor will stay at the center of the screen, and it will be invisible
    glfwSetInputMode(window.getWindow(), GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    // Set mouse input callback function
    glfwSetCursorPosCallback(window.getWindow(), mouse_callback);

    // Set keyboard input callback function
    glfwSetKeyCallback(window.getWindow(), key_callback);

    // Initialize GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cerr << "ERROR! FAILED TO LOAD GLAD!" << std::endl;
        return -1;
    }

    glfwSwapInterval(1); // 0 = disable VSync, 1 = enable VSync

    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glDepthMask(GL_TRUE);


    // Create, compile, and run a vertex and fragment shader
    Shader shader("../shaders/vertex.glsl", "../shaders/fragment.glsl"); //TODO: Rename 'shader'!
    Shader textShader("../shaders/text-vertex.glsl", "../shaders/text-fragment.glsl");

    // WORLD DATA/GENERATION
    // ----------------
    // Create a chunk manager
    ChunkManager chunkManager;

    // Create a noise object
    Noise perlin(65037895);

    auto startTime = std::chrono::high_resolution_clock::now();
    // Generate a grid of chunks
    for (int x = -10; x < 10; x++)
    {
        for (int y = 0; y < 2; y++)
        {
            for (int z = -10; z < 10; z++)
            {
                chunkManager.addCurrentChunk({x, y, z}, perlin); // Takes a chunkCoords struct
            }
        }
    }

    // Give each of those chunks associated OpenGL data
    for (int i = 0; i < chunkManager.currentChunks.size(); i++)
    {
        chunkManager.generateChunk(chunkManager.currentChunks[i]);
    }
    auto endTime = std::chrono::high_resolution_clock::now();

    std::chrono::duration<double, std::milli> duration = endTime - startTime;
    std::cout << "All chunks generated in " << duration.count() << " ms\n";

    
    // TEXTURES
    // --------
    // Create a texture manager and load the texture atlas
    TextureManager myTextureManager;
    GLuint textureAtlas, fontAtlas;
    myTextureManager.loadAtlas(textureAtlas, "../textures/atlas.png");
    myTextureManager.loadAtlas(fontAtlas, "../textures/text-atlas.png");
    // Set the textureAtlas uniform in fragment.glsl
    shader.use();
    glUniform1i(glGetUniformLocation(shader.program, "textureAtlas"), 0);
    textShader.use();
    glUniform1i(glGetUniformLocation(textShader.program, "fontAtlas"), 0);


    TextRenderer textRenderer(myTextureManager);
   

    glClearColor(0.392f, 0.584f, 0.929f, 1.0f);


    int FPS;
    auto lastTime = std::chrono::steady_clock::now();
    double updateInterval = 0.5; // seconds  
    // RENDER LOOP
    // -----------
    while (!glfwWindowShouldClose(window.getWindow()))
    {
        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;
        processInput(window.getWindow());
        //checkCollisions(chunkManager);

        // Get the current frames per second
        // This is only called once every updateInterval to keep things readable
        auto currentTime = std::chrono::steady_clock::now();
        std::chrono::duration<double> elapsed = currentTime - lastTime;
        if (elapsed.count() >= updateInterval)
        {
            FPS = static_cast<int>(1/deltaTime); 
            lastTime = currentTime; 
        }

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Matrix transformations (camera)
        glm::mat4 view = glm::lookAt(cameraPosition, cameraPosition + cameraFront, cameraUp);
        glm::mat4 projection = glm::perspective(glm::radians(45.0f), (float)window.getWidth() / (float)window.getHeight(), 0.1f, 512.0f); 
        shader.use();
        unsigned int viewLoc = glGetUniformLocation(shader.program, "view");
        unsigned int projectionLoc = glGetUniformLocation(shader.program, "projection"); 
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection)); 
        
        // Render world
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, textureAtlas);
        chunkManager.renderWorld(shader.program);

        // Render text 
        std::string FPStext = std::to_string(FPS);  
        textRenderer.addText("POOPOOVOXELS 0.0.1", 25, 25, 40);
        textRenderer.addText("FPS: ", 25, 75, 40);
        textRenderer.addText(FPStext, 200, 75, 40);
        textRenderer.generateText();
        textRenderer.renderText(textShader, fontAtlas, window);
        
        // Swap buffers
        glfwSwapBuffers(window.getWindow());

        // Poll and process events
        glfwPollEvents(); 
    }

    glfwTerminate();
    return 0;
}


// OTHER FUNCTIONS
// ---------------
// Dynamically change OpenGl's viewport based on window size (it shouldn't change)
// Window size is the monitor's resolution by default
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

// Detect mouse input
void mouse_callback(GLFWwindow* window, double xposIn, double yposIn)
{
    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);

    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos; // reversed since y-coordinates go from bottom to top
    lastX = xpos;
    lastY = ypos;

    float sensitivity = 0.1f; // change this value to your liking
    xoffset *= sensitivity;
    yoffset *= sensitivity;

    yaw += xoffset;
    pitch += yoffset;

    // make sure that when pitch is out of bounds, screen doesn't get flipped
    if (pitch > 89.0f)
        pitch = 89.0f;
    if (pitch < -89.0f)
        pitch = -89.0f;

    glm::vec3 front;
    front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    front.y = sin(glm::radians(pitch));
    front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    cameraFront = glm::normalize(front);
}

// Detect keyboard input
// This is for single button presses, not continous input (i.e. holding down w)
void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    // Esc closes the window
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) 
    {
        glfwSetWindowShouldClose(window, true);
    }
    // Tab to toggle wireframe mode
    if ((glfwGetKey(window, GLFW_KEY_TAB) == GLFW_PRESS) && !isWireframe) 
    {
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        isWireframe = true;
    } 
    else if ((glfwGetKey(window, GLFW_KEY_TAB) == GLFW_PRESS) && isWireframe) {
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        isWireframe = false;
    }
}

// Detetct keyboard input
// This is for continuous input that needs to checked every frame
void processInput(GLFWwindow *window)
{ 
    const float cameraSpeed = 15.0f * deltaTime;
    // Movement with WASD
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        cameraPosition += cameraSpeed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        cameraPosition -= cameraSpeed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        cameraPosition -= glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        cameraPosition += glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
}
/*
void checkCollisions(ChunkManager& chunkManager)
{
    float minX, minY, minZ, maxX, maxY, maxZ;
    // The player is 0.6x1.8x0.6 blocks
    // While the player's height is 1.8, their eye level is at 1.7
    minX = cameraPosition.x - 0.3f;
    minY = cameraPosition.y - 1.8f;
    minZ = cameraPosition.z - 0.3f;
    maxX = cameraPosition.x + 0.3f;
    maxY = cameraPosition.y + 0.1f;
    maxZ = cameraPosition.z + 0.3f;

    int chunkX = std::floor(cameraPosition.x / 32);
    int chunkY = std::floor(cameraPosition.y / 32);
    int chunkZ = std::floor(cameraPosition.z / 32);
    int blockX = static_cast<int>(cameraPosition.x) % 32;
    if (blockX < 0) blockX = 32 + blockX;
    int blockY = static_cast<int>(cameraPosition.y) % 32;
    if (blockY < 0) blockY = 32 + blockY;
    int blockZ = static_cast<int>(cameraPosition.z) % 32;
    if (blockZ < 0) blockZ = 32 + blockZ;

    //std::cout << cameraPosition.x << ", " << cameraPosition.y << ", " << cameraPosition.z << std::endl;

    //std::cout << " (" << blockX << ", " << blockY << ", " << blockZ << ")     ";
    Chunk* currentChunk = chunkManager.getChunk({chunkX, chunkY, chunkZ});
    bool blockIsAir = true;
    if(currentChunk != nullptr) 
    {
        blockIsAir = currentChunk->isBlockEmpty(blockX, blockY, blockZ);
        glm::vec3 velocity = getVelocity();
        //std::cout << "(" << velocity.x << ", " << velocity.y << ", " << velocity.z << ")" << std::endl;
        if (velocity.y < 0)
        {
            bool belowIsAir = currentChunk->isBlockEmpty(blockX, minY, blockZ);
            if (!belowIsAir)
            {
                cameraPosition.y = blockY + 1.8;
            }
            if (minY < 40)
            {
                cameraPosition.y = 40 + 1.8;
            }
        }
        if (minY < 40)
        {
            cameraPosition.y = 40 + 1.8;
        }
    } 
}

glm::vec3 getVelocity()
{
    float deltaX = cameraPosition.x - initialXPos;
    float deltaY = cameraPosition.y - initialYPos;
    float deltaZ = cameraPosition.z - initialZPos;
    glm::vec3 velocity = {deltaX, deltaY, deltaZ};
    
    initialXPos = cameraPosition.x;
    initialYPos = cameraPosition.y;
    initialZPos = cameraPosition.z;

    return velocity;
}
*/

