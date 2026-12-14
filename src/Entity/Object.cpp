#include "Object.hpp"
#include "Core/SceneManagement/Scene.hpp"
#include "Core/SceneManagement/SceneManager.hpp"

void Object::Release() const
{
    if (m_RefCount > 0 && --m_RefCount == 0)
    {
        GC::Add(const_cast<Object *>(this));
    }
}

void Object::Retain() const
{
    ++m_RefCount;
}

void Object::Destroy(Object *obj)
{
    if (!obj || obj->IsDestroyed())
        return;
    obj->m_IsDestroyed = true;
}


Object *Object::Clone() const { return nullptr; }
uint32_t Object::GetRefCount() const { return m_RefCount; }

bool Object::IsDestroyed() const  { return m_IsDestroyed; }
