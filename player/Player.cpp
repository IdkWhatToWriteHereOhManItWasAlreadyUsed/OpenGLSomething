#include "Player.h"

Player::Player(const glm::vec3& position)
    : camera(position + glm::vec3(0.0f, PLAYER_EYE_HEIGHT, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f))
    , height(PLAYER_HEIGHT)
    , width(PLAYER_WIDTH)
    , eyeHeight(PLAYER_EYE_HEIGHT)
    , isOnGround(true)
    , velocity(0.0f)
    , gravity(PLAYER_GRAVITY)
    , jumpForce(PLAYER_JUMP_FORCE)
{
}

void Player::Update(float deltaTime)
{
    if (!isOnGround) {
        velocity.y -= gravity * deltaTime;
    }
    camera.Position += velocity * deltaTime;
    if (camera.Position.y <= eyeHeight) {
        camera.Position.y = eyeHeight;
        velocity.y = 0.0f;
        isOnGround = true;
    }
    velocity.x *= 0.9f;
    velocity.z *= 0.9f;
}

void Player::ProcessKeyboard(Camera_Movement direction, float deltaTime)
{
    camera.ProcessKeyboard(direction, deltaTime);
}

void Player::ProcessMouseMovement(float xoffset, float yoffset, bool constrainPitch)
{
    camera.ProcessMouseMovement(xoffset, yoffset, constrainPitch);
}

void Player::ProcessMouseScroll(float yoffset)
{
    camera.ProcessMouseScroll(yoffset);
}

void Player::SetPosition(const glm::vec3& position)
{
    camera.Position = position + glm::vec3(0.0f, eyeHeight, 0.0f);
}

void Player::SetRotation(float yaw, float pitch)
{
    camera.Yaw = yaw;
    camera.Pitch = pitch;
    camera.updateCameraVectors();
}