#pragma once
#include "Entity/Object.hpp"

class GameObject;

class Component : public Object
{
public:
    GameObject *gameObject = nullptr;

    virtual ~Component() = default;
    virtual void Awake() {}
    virtual void OnDestroy() {}

private:
    virtual void Update() {}
    virtual void LateUpdate() {}
    
    friend class GameObject;
};