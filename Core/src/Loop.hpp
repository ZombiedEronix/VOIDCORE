#pragma once
#include <vector>
#include <algorithm>
#include <cstdint>

namespace VoidCore
{

    enum class Stage : uint8_t
    {
        Initialization = 0,
        BeginFrame = 1,
        FixedUpdate = 2,
        Update = 3,
        EndFrame = 4,
        Shutdown = 5
    };

    using StepFn = void (*)();

    struct LoopEntry
    {
        int order;
        StepFn fn;
    };

    class Loop
    {
    public:
        static void Register(Stage stage, int order, StepFn fn)
        {
            auto &list = GetList(stage);
            list.push_back({order, fn});
            std::sort(list.begin(), list.end(), [](const LoopEntry &a, const LoopEntry &b)
                      { return a.order < b.order; });
        }

        static void Execute(Stage stage)
        {
            for (const auto &entry : GetList(stage))
            {
                entry.fn();
            }
        }

    private:
        static std::vector<LoopEntry> &GetList(Stage stage)
        {
            static std::vector<LoopEntry> lists[6];
            return lists[static_cast<uint8_t>(stage)];
        }
    };

#define VOID_HOOK_CONCAT_IMPL(x, y) x##y
#define VOID_HOOK_CONCAT(x, y) VOID_HOOK_CONCAT_IMPL(x, y)

#define VOID_HOOK_STAGE(stage, order, func) \
    static inline bool VOID_HOOK_CONCAT(_void_hook_, __LINE__) = []() { \
        VoidCore::Loop::Register(stage, order, &func); \
        return true; }()

}