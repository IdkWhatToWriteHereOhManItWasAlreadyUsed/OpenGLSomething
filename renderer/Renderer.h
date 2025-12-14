#pragma once

#include <vector>
#include "Mesh.h"
#include "Shader.h"
#include "Frustum.h"
#include <memory>

class Renderer
{
public:
	std::unique_ptr<Shader> defaultShader;
	std::unique_ptr<Shader> transparentShader;
	std::unique_ptr<Shader> hilightShader;
public:
	Renderer();
	~Renderer();
	void Initialise();
	bool InitShaders();
	void AddToBatch(Mesh* mesh);
	void Clear();
	void ClearBarchQueue() { m_batchQueue.clear(); }
	void RenderMeshes(const glm::mat4& model, const  glm::mat4& view, const  glm::mat4& projection);
	void SetRenderingParams(int i);

private:
	void InitTexture();
	void ActivateTexture();
private:
	void SetSolidRenderingParams();
	void SetTransparentRenderingParams();
	// void SetWaterRenderingParams;
private:
	GLuint m_blocksTextureAtlas = 0;
	std::vector<Mesh*> m_batchQueue;


};