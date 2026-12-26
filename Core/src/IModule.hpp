#pragma once
#include <string>
#include <vector>
#include <memory>
#include <algorithm>

namespace VoidCore
{
    class IModule
    {
    public:
        virtual ~IModule() = default;

        virtual void Initialize(int argc, char* argv[]) = 0;
        
        virtual void Update(float deltaTime) { (void)deltaTime; }

        virtual void Shutdown() = 0;

        virtual int GetPriority() const { return 0; }
    };

    class ModuleManager
    {
    public:
        static ModuleManager& Get()
        {
            static ModuleManager instance;
            return instance;
        }

        void Register(std::unique_ptr<IModule> module)
        {
            m_modules.push_back(std::move(module));
        }

        void InitializeAll(int argc, char* argv[])
        {
            std::sort(m_modules.begin(), m_modules.end(), [](const auto& a, const auto& b) {
                return a->GetPriority() < b->GetPriority();
            });

            for (auto& mod : m_modules)
            {
                mod->Initialize(argc, argv);
            }
        }

        void UpdateAll(float deltaTime)
        {
            for (auto& mod : m_modules)
            {
                mod->Update(deltaTime);
            }
        }

        void ShutdownAll()
        {
            for (auto it = m_modules.rbegin(); it != m_modules.rend(); ++it)
            {
                (*it)->Shutdown();
            }
            m_modules.clear();
        }

    private:
        ModuleManager() = default;
        ~ModuleManager() = default;
        std::vector<std::unique_ptr<IModule>> m_modules;
    };

}

#define VOID_REGISTER_MODULE(ModuleClassName, PriorityValue) \
    static struct ModuleClassName##_ModuleRegistration { \
        ModuleClassName##_ModuleRegistration() { \
            class PrioritizedModule : public ModuleClassName { \
            public: \
                int GetPriority() const override { return PriorityValue; } \
            }; \
            VoidCore::ModuleManager::Get().Register(std::make_unique<PrioritizedModule>()); \
        } \
    } ModuleClassName##_module_registration_instance;
