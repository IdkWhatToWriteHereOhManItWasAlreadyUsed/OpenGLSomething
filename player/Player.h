#pragma once

#include "../core/Camera.h"
#include <glm/glm.hpp>

class Player
{
public:
    Player(const glm::vec3& position = glm::vec3(0.0f, 0.0f, 0.0f));
    ~Player() = default;

    void Update(float deltaTime);
    void ProcessKeyboard(Camera_Movement direction, float deltaTime);
    void ProcessMouseMovement(float xoffset, float yoffset, bool constrainPitch = true);
    void ProcessMouseScroll(float yoffset);

    const glm::vec3& GetPosition() const { return camera.Position; }
    const glm::vec3& GetFront() const { return camera.Front; }
    const glm::vec3& GetRight() const { return camera.Right; }
    const glm::vec3& GetUp() const { return camera.Up; }

    float GetYaw() const { return camera.Yaw; }
    float GetPitch() const { return camera.Pitch; }
    float GetZoom() const { return camera.Zoom; }

    void SetPosition(const glm::vec3& position);
    void SetRotation(float yaw, float pitch);

    Camera& GetCamera() { return camera; }
    const Camera& GetCamera() const { return camera; }

    glm::mat4 GetViewMatrix() const { return camera.GetViewMatrix(); }

    float GetHeight() const { return height; }
    float GetWidth() const { return width; }
    float GetEyeHeight() const { return eyeHeight; }

    void SetMovementSpeed(float speed) { camera.MovementSpeed = speed; }
    float GetMovementSpeed() const { return camera.MovementSpeed; }

private:
    Camera camera;

    float height;      
    float width;      
    float eyeHeight;  

    bool isOnGround;
    glm::vec3 velocity;
    float gravity;
    float jumpForce;
};

const float PLAYER_HEIGHT = 1.8f;
const float PLAYER_WIDTH = 0.6f;
const float PLAYER_EYE_HEIGHT = 1.62f;
const float PLAYER_GRAVITY = 9.81f;
const float PLAYER_JUMP_FORCE = 5.0f;