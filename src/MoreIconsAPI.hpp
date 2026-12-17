#pragma once
#include <Geode/Geode.hpp>
#include <Geode/loader/Dispatch.hpp>
#include <string>
#include <string_view>

// Integrazione event-export con More Icons (hiimjustin000.more_icons v3.0.2)
// Funziona su Windows e Android64 e resta sicura anche se More Icons non è installata
#define MI_INTERNAL_STRING(str) std::string(str, sizeof(str) - 1)
#define MI_INTERNAL_EXPAND(suffix) MI_INTERNAL_STRING("hiimjustin000.more_icons/" suffix)

#define MI_INTERNAL_EXP(ret, name, params, args, def) { \
    using FnType = GEODE_EVENT_EXPORT_GET_FNTYPE(ret, params, GEODE_EVENT_EXPORT_UNIQ_NAME(name)); \
    static auto storage = geode::geode_internal::callEventExportListener<FnType>(MI_INTERNAL_EXPAND(#name)); \
    if (!storage) return def; \
    return storage args; \
}

#define MI_INTERNAL_EXP_MEMBER_REF(Class, ret, name, params, quals, args) { \
    using FnType = GEODE_EVENT_EXPORT_GET_MEMBERFNTYPE(Class, ret, params, quals, GEODE_EVENT_EXPORT_UNIQ_NAME(name)); \
    static auto storage = geode::geode_internal::callEventExportListener<FnType>(MI_INTERNAL_EXPAND(#Class "::" #name)); \
    if (!storage) { \
        static std::string dummy{}; \
        return dummy; \
    } \
    return storage args; \
}

class IconInfo {
public:
    IconInfo() = delete;
    const std::string& getName() const
        MI_INTERNAL_EXP_MEMBER_REF(IconInfo, const std::string&, getName, (), const, (this));
};

namespace more_icons {
    static constexpr std::string_view ID = "hiimjustin000.more_icons";

    inline bool isLoaded() {
        return geode::Loader::get()->getLoadedMod("hiimjustin000.more_icons") != nullptr;
    }

    inline IconInfo* activeIcon(IconType type, bool dual = false)
        MI_INTERNAL_EXP(IconInfo*, activeIcon, (IconType, bool), (type, dual), nullptr);

    inline IconInfo* setIcon(IconInfo* info, IconType type, bool dual = false)
        MI_INTERNAL_EXP(IconInfo*, setIcon, (IconInfo*, IconType, bool), (info, type, dual), nullptr);

    inline IconInfo* getIcon(std::string_view name, IconType type)
        MI_INTERNAL_EXP(IconInfo*, getIcon, (std::string_view, IconType), (name, type), nullptr);

    inline void updateSimplePlayer(SimplePlayer* player, IconInfo* info)
        MI_INTERNAL_EXP(void, updateSimplePlayer, (SimplePlayer*, IconInfo*), (player, info),);
}

#undef MI_INTERNAL_STRING
#undef MI_INTERNAL_EXPAND
#undef MI_INTERNAL_EXP
#undef MI_INTERNAL_EXP_MEMBER_REF
