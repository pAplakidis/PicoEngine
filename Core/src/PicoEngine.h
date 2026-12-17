#pragma once

#include "Asssets/AnimationClip.h"
#include "Application.h"
#include "Window.h"

#include "Camera/OrthographicCamera.h"
#include "Camera/OrthographicCameraController.h"
#include "Component/AnimatorComponent.h"
#include "Component/BoxCollider2DComponent.h"
#include "Component/RigidBody2DComponent.h"
#include "Component/ScriptComponent.h"
#include "Component/SpriteRendererComponent.h"
#include "Component/TagComponent.h"
#include "Component/TransformComponent.h"

#include "Entity.h"
#include "Event/ApplicationEvent.h"
#include "Event/Event.h"
#include "Event/KeyEvent.h"
#include "Event/MouseEvent.h"

#include "ImGui/ImGuiLayer.h"
#include "Layer.h"
#include "LayerStack.h"

#include "Physics/AABB.h"
#include "Physics/Collision2D.h"
#include "Physics/CollisionContact2D.h"
#include "Physics/IStaticCollisionProvider2D.h"
#include "Physics/PhysicsWorld2D.h"

#include "Renderer/GL/BatchVertex.h"
#include "Renderer/GL/IndexBuffer.h"
#include "Renderer/GL/OpenGLRendererAPI.h"
#include "Renderer/GL/Shader.h"
#include "Renderer/GL/SubTexture2D.h"
#include "Renderer/GL/Texture.h"
#include "Renderer/GL/VertexArray.h"
#include "Renderer/GL/VertexBuffer.h"
#include "Renderer/GL/VertexBufferLayout.h"

#include "Renderer/Renderer.h"
#include "Renderer/Renderer2D.h"
#include "Renderer/RendererAPI.h"
#include "Renderer/RendererCommand.h"
#include "Renderer/RendererDebugSettings.h"

#include "Scene.h"

#include "Systems/AnimationSystem.h"
#include "Systems/CollisionSystem2D.h"

#include "GLCore/OpenGLDebug.h"
#include "Util/Log.h"
#include "Util/Utils.h"
#include "Util/Geometry/PrimitiveFactory.h"
#include "Util/Input.h"
