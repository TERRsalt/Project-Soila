#pragma once

#include <raylib.h>

#include <cmath>

#include "camera.hpp"

namespace shaders {
class ShaderClass {
    void init() const {
        cube.materials[0].shader = shader;

        shader.locs[SHADER_LOC_MATRIX_MODEL] = GetShaderLocation(shader, "uModel");
        shader.locs[SHADER_LOC_MATRIX_VIEW] = GetShaderLocation(shader, "uView");
        shader.locs[SHADER_LOC_MATRIX_PROJECTION] = GetShaderLocation(shader, "uProjection");

        shader.locs[SHADER_LOC_MAP_DIFFUSE] = GetShaderLocation(shader, "uMaterial.diffuse");
        shader.locs[SHADER_LOC_MAP_SPECULAR] = GetShaderLocation(shader, "uMaterial.specular");

        cube.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = LoadTexture("assets/diffuse.png");
        cube.materials[0].maps[MATERIAL_MAP_SPECULAR].texture = LoadTexture("assets/specular.png");

        setUniform("uDirectionalLight.direction", Vector3(-0.2f, -1.0f, -0.3f));
        setUniform("uDirectionalLight.ambient", Vector3(0.2f, 0.2f, 0.2f));
        setUniform("uDirectionalLight.diffuse", Vector3(1.0f, 1.0f, 1.0f));
        setUniform("uDirectionalLight.specular", Vector3(0.5f, 0.5f, 0.5f));
        setUniform("uMaterial.shininess", 32.0f);

        for (int i = 0; i < 4; i++) {
            constexpr Vector3 uPointLightsPositions[4] = {
                {0.0, 0.0, 0.0},
                {4.0, 4.0, 4.0},
                {9.0, -8.0, 0.0},
                {9.0, -17.0, -9.0}
            };
            setUniform(TextFormat("uPointLights[%d].position", i), uPointLightsPositions[i]);

            setUniform(TextFormat("uPointLights[%d].ambient", i), Vector3(0.05f, 0.05f, 0.05f));
            setUniform(TextFormat("uPointLights[%d].diffuse", i), Vector3(2.0f, 2.0f, 2.0f));
            setUniform(TextFormat("uPointLights[%d].specular", i), Vector3(1.0f, 1.0f, 1.0f));

            setUniform(TextFormat("uPointLights[%d].constant", i), 1.0f);
            setUniform(TextFormat("uPointLights[%d].linear", i), 0.09f);
            setUniform(TextFormat("uPointLights[%d].quadratic", i), 0.032f);
        }

        setUniform("uSpotLight.ambient", Vector3(0.0f, 0.0f, 0.0f));
        setUniform("uSpotLight.diffuse", Vector3(0.0f, 0.0f, 0.0f));
        setUniform("uSpotLight.specular", Vector3(0.0f, 0.0f, 0.0f));
        setUniform("uSpotLight.cutOff", cosf(0 * DEG2RAD));
        setUniform("uSpotLight.outerCutOff", cosf(0 * DEG2RAD));
    }

    void setUniform(const char* name, const float value) const {
        SetShaderValue(shader, GetShaderLocation(shader, name), &value, SHADER_UNIFORM_FLOAT);
    }
    void setUniform(const char* name, const Vector3 value) const {
        SetShaderValue(shader, GetShaderLocation(shader, name), &value, SHADER_UNIFORM_VEC3);
    }

public:
    const Shader shader = LoadShader("shaders/shader.vert", "shaders/shader.frag");

    const Model cube = LoadModelFromMesh(GenMeshCube(1.0f, 1.0f, 1.0f));

    ShaderClass() { init(); }

    ~ShaderClass() {
        UnloadModel(cube);
        UnloadShader(shader);
    }

    void update() const {
        setUniform("uViewPosition", namecamera::camera.camera.position);
        setUniform("uSpotLight.position", namecamera::camera.camera.position);
        setUniform("uSpotLight.direction", Vector3(namecamera::camera.camera.target.x - namecamera::camera.camera.position.x,
            namecamera::camera.camera.target.y - namecamera::camera.camera.position.y,
            namecamera::camera.camera.target.z - namecamera::camera.camera.position.z));
    }
};

extern ShaderClass *shader;
}