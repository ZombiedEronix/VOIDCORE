#pragma once
#include <vector>
#include <memory>
#include <string>

#include "Entity/Components/Base/Behaviour.hpp"
#include "Entity/Components/Base/Component.hpp"
#include "Entity/Components/System/Transform.hpp"
#include "Entity/Object.hpp"
#include "GameObject.hpp"

namespace VoidCore::SceneManagement
{
	class Scene;
}

class GameObject : public Object
{
public:
	Transform *transform;
	std::vector<Component *> components;
	GameObject();
	~GameObject();

	GameObject *Clone() const override;

	template <typename T>
	T *GetComponent() const;
	template <typename T, typename... Args>
	T *AddComponent(Args &&...args);

	friend class VoidCore::SceneManagement::Scene;

private:

	void Awake();
	void Start();
	void OnDestroy();

	void Update();
	void LateUpdate();

	bool isDestroyed = false;
};

template <typename T, typename... Args>
T *GameObject::AddComponent(Args &&...args)
{
	auto comp = new T(std::forward<Args>(args)...);

	comp->gameObject = this;
	components.push_back(comp);
	return comp;
}

template <typename T>
T *GameObject::GetComponent() const
{
	for (auto &comp : components)
	{
		if (T *casted = dynamic_cast<T *>(comp))
		{
			return casted;
		}
	}
	return nullptr;
}