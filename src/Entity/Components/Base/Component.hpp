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
    virtual Component *Clone() const { return nullptr; }

private:
    virtual void Update() {}
    virtual void LateUpdate() {}

    friend class GameObject;
};

template <typename Derived, typename Base = Component>
class ClonableComponent : public Base
{
public:
    Component *Clone() const override
    {
        return new Derived(static_cast<const Derived &>(*this));
    }
};