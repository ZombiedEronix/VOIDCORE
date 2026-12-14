#pragma once
#include <cstdint>
#include <string>
#include "Core/GarbageCollector/GC.hpp"

class GameObject;

class Object
{
private:
    mutable uint32_t m_RefCount = 0; ///< Object references
    bool m_IsDestroyed = false;      ///< Is the object destroyed
    mutable bool m_InGarbage = false; //< Is it already garbage (To protect against double deletes by the garbage collector)
    void Retain() const;
    void Release() const;

    friend class GC;
    template <typename T>
    friend class Ref;

public:
    std::string name; ///< Object name

    /// @brief Marks the object as destroyed for safe destruction at the end of the frame
    /// @param obj A pointer to the object being destroyed
    static void Destroy(Object *obj);


    /// @brief Clones the object.
    /// @return The cloned object
    virtual Object *Clone() const;

    uint32_t GetRefCount() const;

    bool IsDestroyed() const;

    virtual ~Object() = default;
};

/// @brief Cleans up accumulated garbage per frame.
inline void GC::Collect()
{
    for (Object *obj : garbage)
    {
        if (obj->GetRefCount() == 0)
        {
            delete obj;
        }
        else
        {
            obj->m_InGarbage = false;
        }
    }
    garbage.clear();
}