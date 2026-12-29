#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <cmath>
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <random>
#include <map>
#include <utility>
#define GLT_IMPLEMENTATION
#define GLT_MANUAL_VIEWPORT
#include "gltext.h"

int s = 12;
int sides = s*s*3 - 2;
float molecule_rad = 0.002f;

float jarvisMakeThisFluidViscous = -2.0f;

float cube_len = 2.0f;

float spawn_cube_len = 0.4f;

float splitCells = 40;
float gridCells = std::pow(splitCells, 3);
float smoothing_rad = cube_len / splitCells / 2;

float restDensity = 200000;
float POLY6 = 315.0f / (64.0f * 3.14f * powf(smoothing_rad, 9));
float SPIKY = 45.0f / (3.14f * powf(smoothing_rad, 6));

class Molecule {
    public:
        float velX;
        float velY;
        float velZ;
        float x;
        float y;
        float z;
        float r;
        float g;
        float b;
        float density;
        float pressure;
        glm::vec3 viscosityForce;
};

std::vector<Molecule> molecules;

// circle
std::vector<float> drawMolecules() {
    std::vector<float> vertices;

    int h = 20;

    for (int i = 0; i < h; i++) {
        for (int j = 0; j < h; j++) {
            for (int k = 0; k < h; k++) {
                Molecule mol{0.0f, 0.0f, 0.0f, spawn_cube_len * i/h, spawn_cube_len * j/h, spawn_cube_len * k/h + 0.2f, 1.0f, 1.0f, 1.0f};
                molecules.insert(molecules.end(), mol);
            }
        }        
    };

    for (Molecule mol : molecules) {

        for (int i = 0; i < s; i++) {

            float theta = 1.0f * 3.14f * float(i) / s;

            for (int j = 0; j < s; j++) {
                float phi = 2.0f * 3.14f * float(j-2) / s;

                float x = molecule_rad * sinf(theta) * cosf(phi);
                float y = molecule_rad * sinf(theta) * sinf(phi);
                float z = molecule_rad * cosf(theta);

                vertices.insert(vertices.end(), {x + mol.x, y + mol.y, z + mol.z, mol.r, mol.g, mol.b});

                phi = 2.0f * 3.14f * float(j-1) / s;
                theta = 1.0f * 3.14f * float(i) / s;

                x = molecule_rad * sinf(theta) * cosf(phi);
                y = molecule_rad * sinf(theta) * sinf(phi);
                z = molecule_rad * cosf(theta);

                vertices.insert(vertices.end(), {x + mol.x, y + mol.y, z + mol.z, mol.r, mol.g, mol.b});

                phi = 2.0f * 3.14f * float(j) / s;
                theta = 1.0f * 3.14f * float(i+1) / s;

                x = molecule_rad * sinf(theta) * cosf(phi);
                y = molecule_rad * sinf(theta) * sinf(phi);
                z = molecule_rad * cosf(theta);

                vertices.insert(vertices.end(), {x + mol.x, y + mol.y, z + mol.z, mol.r, mol.g, mol.b});
            }
        }
    };

    return vertices;
};

// camera stuff
glm::vec3 camPos = glm::vec3{0.5f, 0.5f, 2.0f};
glm::vec3 camFront = glm::vec3{0.0f, 0.0f, -1.0f};
glm::vec3 camUp = glm::vec3{0.0f, 1.0f, 0.0f};

float yaw = -90.0f;
float pitch = 0.0f;
float lastX = 400.0f;
float lastY = 400.0f;
bool firstMouse = true;

void cursor_data(GLFWwindow*, double xpos, double ypos) {
    if (firstMouse) {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    };

    float dx = lastX - xpos;
    float dy = ypos - lastY;

    lastX = xpos;
    lastY = ypos;

    yaw -= dx;
    pitch = glm::clamp(pitch - dy, -89.9f, 89.9f);

    glm::vec3 f = {
        cos(glm::radians(yaw)) * cos(glm::radians(pitch)),
        sin(glm::radians(pitch)),
        sin(glm::radians(yaw)) * cos(glm::radians(pitch)),
    };

    camFront = glm::normalize(f);
};

std::vector<float> myVertices = drawMolecules();

void addMolecule() {
    std::random_device rd;
    std::mt19937 mymte(rd());

    std::uniform_real_distribution<> float_dist(-0.8f, 0.8f);

    Molecule mol{0.0f, 0.0f, 0.0f, (float)float_dist(mymte), (float)float_dist(mymte), (float)float_dist(mymte), 0.0f, 1.0f, 0.0f};
    molecules.insert(molecules.end(), mol);

    for (int i = 0; i < s; i++) {
        float theta = 1.0f * 3.14f * float(i) / s;

        for (int j = 0; j < s; j++) {
            float phi = 2.0f * 3.14f * float(j-2) / s;

            float x = molecule_rad * sinf(theta) * cosf(phi);
            float y = molecule_rad * sinf(theta) * sinf(phi);
            float z = molecule_rad * cosf(theta);

            myVertices.insert(myVertices.end(), {x + mol.x, y + mol.y, z + mol.z, mol.r, mol.g, mol.b});

            phi = 2.0f * 3.14f * float(j-1) / s;
            theta = 1.0f * 3.14f * float(i) / s;

            x = molecule_rad * sinf(theta) * cosf(phi);
            y = molecule_rad * sinf(theta) * sinf(phi);
            z = molecule_rad * cosf(theta);

            myVertices.insert(myVertices.end(), {x + mol.x, y + mol.y, z + mol.z, mol.r, mol.g, mol.b});

            phi = 2.0f * 3.14f * float(j) / s;
            theta = 1.0f * 3.14f * float(i+1) / s;

            x = molecule_rad * sinf(theta) * cosf(phi);
            y = molecule_rad * sinf(theta) * sinf(phi);
            z = molecule_rad * cosf(theta);

            myVertices.insert(myVertices.end(), {x + mol.x, y + mol.y, z + mol.z, mol.r, mol.g, mol.b});
        };
    };
};

// void displaceMolecules(const std::vector<std::pair<int, int>>& gridMap, const std::vector<int>& startIndices) {
//     glm::vec3 pos = glm::vec3{1.0f, -1.9f, 1.0f};

//     int firstCellInd = gridMap[10].first;

//     for (int a = -1; a <= 1; a++) {
//         for (int b = -1; b <= 1; b++) {
//             int n = firstCellInd + a*powf(splitCells, 2) + b*splitCells;

//             int first = std::min((int)gridCells, std::max(n - 1, 0));
//             int last = std::max(0, std::min((int)gridCells, n + 2));

//             for (int j = startIndices[first]; j < startIndices[last]; j++) {
//                 Molecule& otherMol = molecules[gridMap[j].second];

//                 float dx = pos[0] - otherMol.x;
//                 float dy = pos[1] - otherMol.y;
//                 float dz = pos[2] - otherMol.z;

//                 float rad = sqrt(dx*dx + dy*dy + dz*dz);

//                 // if radius too big continue
//                 if (rad > 0.4f || rad < 0.0000001f) {
//                     continue;
//                 };

//                 // displace all molecules
//                 glm::vec3 ptp = 10.0f * glm::vec3{pos[0] - otherMol.x, pos[1] - otherMol.y, pos[2] - otherMol.z};
//                 otherMol.x += ptp[0];
//                 otherMol.y += ptp[1];
//                 otherMol.z += ptp[2];
//             }
//         }
//     }
// };

void mouse_data(GLFWwindow* window, const std::vector<std::pair<int, int>>& gridMap, const std::vector<int>& startIndices) {
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        camPos += glm::normalize(glm::cross(camFront, camUp)) * 0.01f;
    }

    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        camPos -= glm::normalize(glm::cross(camFront, camUp)) * 0.01f;
    }

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        camPos += camFront * 0.01f;
    }

    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        camPos -= camFront * 0.01f;
    }

    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
        camPos += camUp * 0.01f;
    }

    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
        camPos -= camUp * 0.01f;
    }

    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) {
        addMolecule();
    }

    // if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS) {
    //     displaceMolecules(gridMap, startIndices);
    // }
};
// sort vector of key and molecule pairs
bool eComp(std::pair<int, int> a, std::pair<int, int> b) {
    return a.first < b.first;
};

float MoleculeDPNeighborTraversal(int molInd, int cellInd, float density, const std::vector<int>& startIndices, const std::vector<std::pair<int, int>>& gridMap) {
    Molecule& mol = molecules[molInd];
    glm::vec3 viscosityForceIThink;

    // clamp
    int first = std::min((int)gridCells, std::max(cellInd - 1, 0));
    int last = std::max(0, std::min((int)gridCells, cellInd + 2));

    for (int j = startIndices[first]; j < startIndices[last]; j++) {
        Molecule& otherMol = molecules[gridMap[j].second];

        float xdis = otherMol.x - mol.x;
        float ydis = otherMol.y - mol.y;
        float zdis = otherMol.z - mol.z;
        float mag = xdis*xdis + ydis*ydis + zdis*zdis;

        // density: sum of mass weighted by distance of each molecule within radius, use pol6 kernel
        if (mag < smoothing_rad*smoothing_rad) {
            float diff = smoothing_rad*smoothing_rad - mag;

            density += POLY6 * powf(diff, 3);
            
            // TODO: add to viscosity force, then put into smoothing kernel, spiky?
            float vw = POLY6 * powf(diff, 3);
            glm::vec3 velVec((otherMol.velX + mol.velX), (otherMol.velY + mol.velY), (otherMol.velZ + mol.velZ));
            mol.viscosityForce += velVec * 0.5f * vw * jarvisMakeThisFluidViscous;
        };

        mol.density = density;

        if (mol.density == 0.0f) {
            mol.density = restDensity;
        }

        mol.pressure = fmaxf(0.0f, density - restDensity);
    };

    return density;
};

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

    GLFWwindow* window = glfwCreateWindow(800, 800, "my program", NULL, NULL);
    if (window == NULL) {
        std::cout << "no window :(" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    // hide cursor
    //glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    // call process_mouse_data whenever mouse moves
    glfwSetCursorPosCallback(window, cursor_data);

    if (!gladLoadGL(glfwGetProcAddress)) {
        std::cerr << "didnt load opengl";
        return -1;
    }

    int fbWidth, fbHeight;
    glfwGetFramebufferSize(window, &fbWidth, &fbHeight);
    glViewport(0, 0, fbWidth, fbHeight);

    gltViewport(fbWidth, fbHeight);

    // text stuff
    gltInit();
    GLTtext* text = gltCreateText();

    GLTtext* testText = gltCreateText();

    glEnable(GL_DEPTH_TEST);    

    // create vao
    unsigned int VAO;
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    // create vbo
    unsigned int myVBO;
    glGenBuffers(1, &myVBO);
    glBindBuffer(GL_ARRAY_BUFFER, myVBO);
    glBufferData(GL_ARRAY_BUFFER, myVertices.size() * sizeof(float), myVertices.data(), GL_STATIC_DRAW);

    // create ebo
    unsigned int myEBO;
    glGenBuffers(1, &myEBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, myEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, myVertices.size() * sizeof(float), myVertices.data(), GL_STATIC_DRAW);

    // create vertex shader
    const char *vertexShaderSource = "#version 330 core\n"
        "layout (location = 0) in vec3 aPos;\n"
        "layout (location = 1) in vec3 aColor;\n"
        "out vec3 ourColor;\n"
        "out vec3 localPos;\n"
        "uniform mat4 view;\n"
        "uniform mat4 proj;\n"
        "void main()\n"
        "{\n"
        "   gl_Position = proj*view*vec4(aPos, 1.0);\n"
        "   localPos = aPos;\n"
        "   ourColor = aColor;\n"
        "}\0";
    unsigned int myVertexShader;
    myVertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(myVertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(myVertexShader);

    // create fragment shader
    const char *fragmentShaderSource = "#version 330 core\n"
        "out vec4 FragColor;\n"
        "in vec3 ourColor;\n"
        "in vec3 localPos;\n"
        "void main()\n"
        "{\n"
        "vec2 xy = localPos.xy / 4.0;\n"
        "float z = sqrt(max(0.0, 1.0 - dot(xy, xy)));\n"
        "vec3 normal = vec3(xy, z);\n"
        "float light = max(dot(normal, normalize(vec3(-0.5, 0.6, 0.8))), 0.15);\n"
        "   FragColor = vec4(ourColor * light, 1.0f);\n"
        "}\0";
    unsigned int fragmentShader;
    fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    // create shader program
    unsigned int shaderProgram;
    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, myVertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
    glUseProgram(shaderProgram);

    glDeleteShader(myVertexShader);
    glDeleteShader(fragmentShader);

    // create vertex attribute pointer POSITION
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // create vertex attribute pointer COLOR
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3* sizeof(float)));
    glEnableVertexAttribArray(1);

    // vector

    glLineWidth(50.0f);

    std::vector<float> myVector = {
        -1.0f, -1.0f, -1.0f, 1.0f, 1.0f, 1.0f, // center
        1.0f, -1.0f, -1.0f, 0.0f, 1.0f, 0.0f, // x
        -1.0f, 1.0f, -1.0f, 1.0f, 1.0f, 1.0f, // y
        1.0f, 1.0f, -1.0f, 0.0f, 0.0f, 1.0f, // x y
        -1.0f, -1.0f, 1.0f, 1.0f, 1.0f, 1.0f, // z
        -1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, // z y
        1.0f, -1.0f, 1.0f, 1.0f, 1.0f, 1.0f, // z x
        1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, // z x y
    };

    std::vector<unsigned int> myVectorIndices = {
        0, 1,
        0, 2,
        1, 3,
        2, 3,
        0, 4,
        4, 5,
        2, 5,
        1, 6,
        4, 6,
        5, 7,
        3, 7,
        6, 7,
    };

    unsigned int myVAOVec;
    unsigned int myVBOVec;
    unsigned int myEBOVec;

    glGenVertexArrays(1, &myVAOVec); // generate 1 vertex array object
    glGenBuffers(1, &myVBOVec); // generate 1 empty gpu memory buffer
    glGenBuffers(1, &myEBOVec);

    glBindVertexArray(myVAOVec); // use this vertex array

    glBindBuffer(GL_ARRAY_BUFFER, myVBOVec); // use this vertex buffer object
    glBufferData(GL_ARRAY_BUFFER, myVector.size() * sizeof(float), myVector.data(), GL_STATIC_DRAW); // allocate gpu memory

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, myEBOVec);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, myVectorIndices.size() * sizeof(unsigned int), myVectorIndices.data(), GL_STATIC_DRAW);

    //       location-start read-xyz   dont-normalize    stride         offset
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
                      // read color (location 1)
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);

    double lastTime = 0.0f;
    int secsPassed = 0;
    int frames = 0;

    gltSetText(text, (" fps: " + std::to_string(secsPassed)).c_str());

    while (!glfwWindowShouldClose(window)) {   
        frames++;
        double timeVal = glfwGetTime() - lastTime;
        if (timeVal >= 1.0f) {
            lastTime = glfwGetTime();
            secsPassed++;
            gltSetText(text, (" fps: " + std::to_string(frames)).c_str());
            frames = 0;
        };

        // vector of grid key, molecule index
        std::vector<std::pair<int, int>> gridMap;

        // sort molecules into grid cells
        for (int i = 0; i < molecules.size(); i++) {
            float mapKey = 0;

            int molInd = i;

            Molecule mol = molecules[molInd];

            // check coords of molecule and sort into a cube in the grid
            for (int i = 0; i < splitCells; i++) {
                if (i*(cube_len/splitCells) - cube_len/2 <= mol.x && mol.x <= (i+1)*(cube_len/splitCells) - cube_len/2) {
                    // something from i*4, i*4+1, i*4+2, i*4+3
                    for (int j = 0; j < splitCells; j++) {
                        if (j*(cube_len/splitCells) - cube_len/2 <= mol.y && mol.y <= (j+1)*(cube_len/splitCells) - cube_len/2) {
                            for (int k = 0; k < splitCells; k++) {
                                if (k*(cube_len/splitCells) - cube_len/2 <= mol.z && mol.z <= (k+1)*(cube_len/splitCells) - cube_len/2) {
                                    // i*4 + j + k is the index i thinky
                                    mapKey = splitCells*(splitCells*i + j) + k;
                                }
                            };
                        }
                    };
                }
            };

            // add molecule to hashmap with the cube its in
            std::pair<int, int> p = {mapKey, molInd};
            gridMap.push_back(p);
        };

        // sort gridKey, Molecule pairs
        sort(gridMap.begin(), gridMap.end(), eComp);

        // store start indices
        std::vector<int> startIndices;
        int ind = 0;
        int currentCell = -1;
        bool newVal = true;

        for (int i = 0; i < gridMap.size(); i++) {
            // new value detected
            if (gridMap[i].first != currentCell) {
                if (currentCell < gridCells) {
                    newVal = true;
                    if (currentCell < gridCells) currentCell++;
                    while (currentCell < gridMap[i].first) {
                        if (currentCell < gridCells) {
                            startIndices.push_back(i);
                            currentCell++;
                        } else {
                            break;
                        }
                    }
                }
            }

            // match detected
            if (gridMap[i].first == currentCell && newVal) {
                ind = i;
                startIndices.push_back(ind);
                newVal = false;
            }
        }

        // add for empty cells at the end
        while (currentCell < gridCells) {
            startIndices.push_back(gridMap.size());
            currentCell++;
        }

        // std::cout << "\nSTART INDICES: ";

        // for (int a : startIndices) {
        //     std::cout << a;
        // };

        // calculating molecule pressure/density: loop through number of gridcells, for each gridcell val loop from startindices index to next one
        for (int i = 0; i < gridMap.size(); i++) {
            //                         molecule index
            Molecule mol = molecules[gridMap[i].second];
            float density = 0.0f;

            // repeat all of these for i - 1 and i + 1 (including those) and i
            // top: n + s
            // bottom: n - s
            // left: n - s^2
            // right: n + s^2
            // top left corner: n - s^2 + s
            // top right corner: n + s^2 + s
            // bottom left corner: n - s^2 - s
            // bottom right corner: n + s^2 - s

            int firstCellInd = gridMap[i].first;

            molecules[gridMap[i].second].viscosityForce = glm::vec3(0.0f, 0.0f, 0.0f);

            for (int a = -1; a <= 1; a++) {
                for (int b = -1; b <= 1; b++) {
                    int n = firstCellInd + a*powf(splitCells, 2) + b*splitCells;
                    density = MoleculeDPNeighborTraversal(gridMap[i].second, n, density, startIndices, gridMap);
                }
            };

            // pressure: density - rest_density, clamp for 0
            molecules[gridMap[i].second].density = density;
            float pressure = fmaxf(0.0f, density - restDensity);
            molecules[gridMap[i].second].pressure = pressure;
            float avgVel = std::sqrt(mol.velX*mol.velX + mol.velY * mol.velY + mol.velZ * mol.velZ) * 20.0f;

            // color molecules
            molecules[gridMap[i].second].r = avgVel/60;
            molecules[gridMap[i].second].g = 1;
            molecules[gridMap[i].second].b = 1.0f - avgVel/60;

            float friction = 0.90f;

            if (mol.x >= 0.9f || mol.x <= -0.9f) {
                molecules[gridMap[i].second].velX *= friction;
                molecules[gridMap[i].second].velX *= -1;
            };

            if (mol.y < -1.0f) {
                molecules[gridMap[i].second].y = -0.98f;
            };

            if (mol.y >= 0.9f || mol.y <= -0.9f) {
                molecules[gridMap[i].second].velY *= friction;
                molecules[gridMap[i].second].velY *= -1;
            };

            if (mol.z >= 0.9f || mol.z <= -0.9f) {
                molecules[gridMap[i].second].velZ *= friction;
                molecules[gridMap[i].second].velZ *= -1;
            };
        };

        float dt = 0.01f;

        // calculate movement based on nearby pressures
        for (int i = 0; i < gridMap.size(); i++) {
            Molecule& mol = molecules[gridMap[i].second];

            float ux = 0;
            float uy = 0;
            float uz = 0;
            float accel = 0;

            int firstCellInd = gridMap[i].first;

            for (int a = -1; a <= 1; a++) {
                for (int b = -1; b <= 1; b++) {
                    int n = firstCellInd + a*powf(splitCells, 2) + b*splitCells;

                    // clamp
                    int first = std::min((int)gridCells, std::max(n - 1, 0));
                    int last = std::max(0, std::min((int)gridCells, n + 2));

                    // calcs
                    for (int j = startIndices[first]; j < startIndices[last]; j++) {
                        Molecule& otherMol = molecules[gridMap[j].second];

                        // dx, dy, dz between molecules
                        float dx = mol.x - otherMol.x;
                        float dy = mol.y - otherMol.y;
                        float dz = mol.z - otherMol.z;

                        // find radius
                        float rad = sqrt(dx*dx + dy*dy + dz*dz);

                        // if radius too big continue
                        if (rad > smoothing_rad || rad < 0.0000001f) {
                            continue;
                        };

                        // avg pressure of pair / neighbors density * spiky function * (h - r) * (h - r)
                        accel = (mol.pressure + otherMol.pressure) / 2 / otherMol.density * SPIKY * (smoothing_rad - rad) * (smoothing_rad - rad);

                        // find unit vectors for x, y, z directions
                        ux += accel * dx/rad;
                        uy += accel * dy/rad;
                        uz += accel * dz/rad;
                    };
                }
            };

            ux += mol.viscosityForce.x;
            uy += mol.viscosityForce.y;
            uz += mol.viscosityForce.z;

            // add to x by multiplying each unit vector by accel due to pressure found
            if (mol.density != 0.0f) {
                molecules[gridMap[i].second].velX += dt * ux / mol.density;
                molecules[gridMap[i].second].velY += dt * uy / mol.density;
                molecules[gridMap[i].second].velZ += dt * uz / mol.density;
            }

            // gravity
            if (mol.y >= -0.99f) {
                molecules[gridMap[i].second].velY -= dt * 10.0f;
            }
        };

        // apply forces
        for (int i = 0; i < molecules.size(); i++) {
            // apply density/pressure to molecule
            Molecule& mol = molecules[i];

            float oldX = mol.x;
            float oldY = mol.y;
            float oldZ = mol.z;

            molecules[i].x += mol.velX * dt;
            molecules[i].y += mol.velY * dt;
            molecules[i].z += mol.velZ * dt;

            // apply to each point of sphere
            for (int j = 0; j < sides+2; j++) {
                myVertices[j*6 + (sides+2)*i*6] += mol.x - oldX;
                myVertices[j*6 + (sides+2)*i*6 + 1] += mol.y - oldY;
                myVertices[j*6 + (sides+2)*i*6 + 2] += mol.z - oldZ;
                myVertices[j*6 + (sides+2)*i*6 + 3] = mol.r;
                myVertices[j*6 + (sides+2)*i*6 + 4] = mol.g;
                myVertices[j*6 + (sides+2)*i*6 + 5] = mol.b;
            }
        };

        glUseProgram(shaderProgram);
        mouse_data(window, gridMap, startIndices);
        
        glm::mat4 view = glm::lookAt(camPos, camPos + camFront, camUp);
        glm::mat4 projection = glm::perspective(glm::radians(60.0f), (float)fbWidth / fbHeight, 0.01f, 100.0f);

        glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "view"), 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "proj"), 1, GL_FALSE, glm::value_ptr(projection));

        glBindBuffer(GL_ARRAY_BUFFER, myVBO);
        glBufferData(GL_ARRAY_BUFFER, myVertices.size() * sizeof(float), myVertices.data(), GL_DYNAMIC_DRAW);

        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // draw text
        gltBeginDraw();
        gltDrawText2D(text, 1.0f, 1.0f, 4.0f);
        gltEndDraw();

        // bind
        glUseProgram(shaderProgram);
        glBindVertexArray(VAO);

        for (int i = 0; i < molecules.size(); i++) {
            glDrawArrays(GL_TRIANGLES, (sides+2)*i, (sides+2));
        }

        glBindVertexArray(myVAOVec);
        glDrawElements(GL_LINES, myVectorIndices.size(), GL_UNSIGNED_INT, 0);

        glBindVertexArray(0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
  
    return 0;
}