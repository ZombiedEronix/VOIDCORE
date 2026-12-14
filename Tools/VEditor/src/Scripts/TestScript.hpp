#include "Entity/Components/Base/Behaviour.hpp"
#include "Core/Debug.h"

class TestScript : public Behaviour
{

public:
    void Start() override
    {
        Debug::Log("STARTED !");
    }

    void Awake() override
    {
        Debug::Log("Awaked !");
    }

    void OnDestroy() override
    {
        Debug::Log("Destroyed");
    }

    void Update() override
    {
        if (!updated)
        {
            Debug::Log("Update!");
            updated = true;
        }
    }

    void LateUpdate() override
    {
        if (!lateUpdated)
        {
            Debug::Log("Late Update!");
            lateUpdated = true;
        }
    }

private:
    bool updated = false;
    bool lateUpdated = false;
};