// dllmain.cpp : Defines the entry point for the DLL application.
#include "pch.h"

#include "Util.h"
#include "Patcher.h"
#include "Scanner.h"

static bool _patchResult = false;

extern "C" __declspec(dllexport) bool PatchResult() { return _patchResult; }
extern "C" __declspec(dllexport) void InitializeASI() { return; }

#define CHECK_UE(name) exeName == (#name "-win64-shipping.exe") || exeName == (#name "-wingdk-shipping.exe")

// DLSS
static void CheckForDLSSPatch(const std::string& exeName, HMODULE exeModule)
{
    // Forgive Me Father 2, The Midnight Walk
    if (CHECK_UE(fmf2) || CHECK_UE(themidnightwalk))
    {
        std::string_view pattern("B8 04 00 00 00 74 03 49 8B C7 "
                                 "8B 34 30 4C 89 A4 24 78 02 00 "
                                 "00 4C 89 B4 24 38 02 00 00 E8 "
                                 "? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 34);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // The Elder Scrolls IV: Oblivion Remastered
    if (CHECK_UE(oblivionremastered))
    {
        // DLSS classic check
        std::string_view patternDLSSCheck1("84 C0 B8 04 00 00 00 74 03 49 8B C7 8B 34 30 4C 89 A4 24 78 02 00 00 4C "
                                           "89 B4 24 38 02 00 00 E8 ? ? ? ? 84 C0 75");
        auto patchAddressDLSSCheck1 = (void*) scanner::GetAddress(exeModule, patternDLSSCheck1, 36);

        if (patchAddressDLSSCheck1 != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddressDLSSCheck1, &patch);
        }

        // IsNvidia under FFXFrameInterpolation
        std::string_view patternDLSSCheck2("84 C0 74 24 48 85 DB 74 1F E8 ? ? ? ? 84 C0 74");
        auto patchAddressDLSSCheck2 = (void*) scanner::GetAddress(exeModule, patternDLSSCheck2, 14);

        if (patchAddressDLSSCheck2 != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddressDLSSCheck2, &patch);
        }

        // IsNvidia under FFXFSR3TemporalUpscaling
        std::string_view patternDLSSCheck3("48 85 C0 74 19 B0 01 48 83 C4 28 C3 E8 ? ? ? ? 84 C0 74");
        auto patchAddressDLSSCheck3 = (void*) scanner::GetAddress(exeModule, patternDLSSCheck3, 17);

        if (patchAddressDLSSCheck3 != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddressDLSSCheck3, &patch);
        }

        _patchResult =
            patchAddressDLSSCheck1 != nullptr && patchAddressDLSSCheck2 != nullptr && patchAddressDLSSCheck3 != nullptr;
        return;
    }

    // Automation
    if (CHECK_UE(automationgame))
    {
        std::string_view pattern("E8 ? ? ? ? 84 C0 75 ? 80 3D ? ? ? ? ? 72 ? 48 8D 05 ? ? ? ? 41 B9 ? ? ? ? 4C 8D 05 ? "
                                 "? ? ? 48 89 44 24 ? 33 D2 33 C9 E8 ? ? ? ? 48 8D 77");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 7);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0xEB };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // 171
    if (CHECK_UE(bgg))
    {
        std::string_view pattern("49 8B C7 74 03 49 8B C5 46 8B 34 30 E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 17);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Super Meat Boy 3D
    if (CHECK_UE(smb))
    {
        std::string_view pattern("42 8B 34 36 E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 9);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // The Talos Principle 2
    if (CHECK_UE(talos2))
    {
        std::string_view pattern("8B 34 30 E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 8);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Bellwright, Deadzone Rogue, RuneScape: Dragonwilds
    if (CHECK_UE(bellwrightgame) || CHECK_UE(deadzonesteam) || CHECK_UE(rsdragonwilds))
    {
        std::string_view pattern("41 8B 34 36 E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 11);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0xEB };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // The Persistence
    if (CHECK_UE(persistence))
    {
        std::string_view pattern("33 C9 3B ? ? ? ? ? 0F 95 C1 EB 02 33 C9 8B 1C 8B E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 23);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Lost Records: Bloom & Rage, F1 Manager 2024
    if (exeName == "bloom&rage.exe" || exeName == "f1manager24.exe")
    {
        std::string_view pattern("49 8B C6 74 03 49 8B C5 46 8B 3C 38 E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 17);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Black Myth: Wukong
    if (CHECK_UE(b1))
    {
        std::string_view pattern("84 C0 75 05 49 8B F4 EB 04 33 C0 8B F0 42 8B 34 36 89 75 90 E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 25);

        // Check for benchmark
        if (patchAddress == nullptr)
        {
            std::string_view pattern2("49 8B C6 74 03 49 8B C5 46 8B "
                                      "3C 38 E8 ? ? ? ? 84 C0 75");
            patchAddress = (void*) scanner::GetAddress(exeModule, pattern2, 17);
        }

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Banishers: Ghosts of New Eden
    // inline patch
    if (CHECK_UE(banishers))
    {
        std::string_view pattern("C6 00 ? E9 ? ? ? ? 85 ? 7E ? 33 D2 44 8B ? 8D 4A");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, -11);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0xEB };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Ghostwire: Tokyo
    // inline patch, double test
    if (exeName == "gwt.exe")
    {
        std::string_view pattern("E8 ? ? ? ? 84 C0 0F 84 ? ? ? ? 81 3D ? ? ? ? ? ? ? ? 0F 85 ? ? ? ? 85");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 13);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // METAL GEAR SOLID Δ: SNAKE EATER, ARK: Survival Ascended
    // inline patch
    if (CHECK_UE(mgsdelta) || exeName == "arkascended.exe")
    {
        std::string_view pattern("49 8B C5 74 03 49 8B C4 81 3D ? ? ? ? ? ? ? ? 44 8B 04 30");

        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 8);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // EVERSPACE 2
    // inline patch
    if (CHECK_UE(es2))
    {
        std::string_view pattern("48 8D ? ? ? ? ? E8 ? ? ? ? 81 3D ? ? ? ? ? ? ? ? 0F 85 ? ? ? ? 85");

        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 12);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // South of Midnight, Little Nightmares III, Hi-Fi RUSH, Lost Soul Aside, Lies of P, Atomic Heart
    // inline patch
    if (exeName == "southofmidnight.exe" || exeName == "littlenightmaresiii.exe" || exeName == "hi-fi-rush.exe" ||
        CHECK_UE(projectlsasteam) || CHECK_UE(lop) || CHECK_UE(atomicheart))
    {
        std::string_view pattern("48 85 C9 74 05 E8 ? ? ? ? 81 3D ? ? ? ? ? ? ? ? 74");

        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 10);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Project Borealis: Prologue
    // inline patch
    if (CHECK_UE(projectborealis))
    {
        std::string_view pattern("B0 01 84 C0 75 05 BB 04 00 00 00 81 3D ? ? ? ? ? ? ? ? 41 8B 1C 1E 74");

        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 11);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Jusant
    // inline patch
    if (CHECK_UE(asc))
    {
        std::string_view pattern("49 8B C4 45 33 FF EB 06 45 33 FF 41 8B C7 81 3D ? ? ? ? ? ? ? ? 44 8B 04 30");

        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 14);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // FINAL FANTASY VII REBIRTH
    // inline patch
    if (exeName == "ff7rebirth_.exe")
    {
        std::string_view pattern(
            "48 2B E0 80 3D ? ? ? ? ? 0F 85 ? ? ? ? 48 83 3D ? ? ? ? ? 0F 84 ? ? ? ? 81 3D ? ? ? ? ? ? ? ? 0F 85");

        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 30);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // DLSS, Stellar Blade
    // inline patch
    if (CHECK_UE(sb))
    {
        // DLSS
        std::string_view patternDLSSCheck1("48 8B C8 81 3D ? ? ? ? ? ? ? ? 45");
        auto patchAddressDLSSCheck1 = (void*) scanner::GetAddress(exeModule, patternDLSSCheck1, 3);

        if (patchAddressDLSSCheck1 != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddressDLSSCheck1, &patch);
        }

        // DLSS UI menu string check
        std::string_view patternDLSSCheck2("74 05 E8 ? ? ? ? 81 3D ? ? ? ? ? ? ? ? 0F");
        auto patchAddressDLSSCheck2 = (void*) scanner::GetAddress(exeModule, patternDLSSCheck2, 7);

        if (patchAddressDLSSCheck2 != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddressDLSSCheck2, &patch);
        }

        _patchResult = patchAddressDLSSCheck1 != nullptr && patchAddressDLSSCheck2 != nullptr;
        return;
    }

    // Grand Theft Auto: The Trilogy – The Definitive Edition - III, Vice City and San Andreas
    // inline patch
    if (exeName == "sanandreas.exe" || exeName == "libertycity.exe" || exeName == "vicecity.exe")
    {
        std::string_view pattern("45 33 E4 E9 ? ? ? ? 81 3D ? ? ? ? ? ? ? ? 74");

        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 8);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Suicide Squad: Kill the Justice League
    // inline patch
    if (exeName == "suicidesquad_ktjl.exe")
    {
        std::string_view pattern("41 BE 24 00 00 00 84 C0 0F 84 ? ? ? ? 81 3D ? ? ? ? ? ? ? ? 0F 85");

        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 14);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Gotham Knights
    // inline patch
    if (exeName == "gothamknights.exe")
    {
        // DLSS classic check
        std::string_view patternDLSSCheck1("48 85 C9 74 05 E8 ? ? ? ? 81 3D ? ? ? ? ? ? ? ? 74");
        auto patchAddressDLSSCheck1 = (void*) scanner::GetAddress(exeModule, patternDLSSCheck1, 10);

        if (patchAddressDLSSCheck1 != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddressDLSSCheck1, &patch);
        }

        // DLSS inputs activation check
        std::string_view patternDLSSCheck2("89 47 38 E9 ? ? ? ? 81 3D ? ? ? ? ? ? ? ? 0F 85");
        auto patchAddressDLSSCheck2 = (void*) scanner::GetAddress(exeModule, patternDLSSCheck2, 8);

        if (patchAddressDLSSCheck2 != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddressDLSSCheck2, &patch);
        }

        // DLSS UI menu string check
        std::string_view patternDLSSCheck3("E8 ? ? ? ? 81 3D ? ? ? ? ? ? ? ? 0F 85");
        auto patchAddressDLSSCheck3 = (void*) scanner::GetAddress(exeModule, patternDLSSCheck3, 5);

        if (patchAddressDLSSCheck3 != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddressDLSSCheck3, &patch);
        }

        _patchResult =
            patchAddressDLSSCheck1 != nullptr && patchAddressDLSSCheck2 != nullptr && patchAddressDLSSCheck3 != nullptr;
        return;
    }

    // Redfall
    // inline patch
    if (exeName == "redfall.exe")
    {
        std::string_view pattern("49 8D 7D 48 E9 ? ? ? ? 81 3D ? ? ? ? ? ? ? ? 0F 85");

        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 9);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // The Outer Worlds 2
    // inline patch
    if (CHECK_UE(theouterworlds2))
    {
        std::string_view pattern("E8 ? ? ? ? 81 3D ? ? ? ? ? ? ? ? 0F 85");

        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 5);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }

        // For Update 1.2.0.1
        else
        {
            std::string_view pattern2("44 8B C0 E8 ? ? ? ? 84 C0 75");
            auto patchAddress2 = (void*) scanner::GetAddress(exeModule, pattern2, 8);

            if (patchAddress2 != nullptr)
            {
                std::vector<BYTE> patch = { 0x0C, 0x01 };
                patcher::PatchAddress(patchAddress2, &patch);
            }

            _patchResult = patchAddress2 != nullptr;
        }
        return;
    }

    // S.T.A.L.K.E.R. 2: Heart of Chornobyl
    // inline patch
    // Both DLSS and SL checks are xrefs to the general isNvidia CMP
    if (CHECK_UE(stalker2))
    {
        std::string_view pattern("E8 ? ? ? ? 84 C0 0F 84 ? ? ? ? 85 FF 7E");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 7);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // CODE VEIN II
    // inline patch
    if (CHECK_UE(codevein2))
    {
        std::string_view pattern("49 8B C4 81 3D ? ? ? ? ? ? ? ? 44 8B 04 30 74");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 3);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Directive 8020
    // inline patch
    if (CHECK_UE(directive8020))
    {
        std::string_view pattern("41 8B DC 81 3D ? ? ? ? ? ? ? ? 41 8B 1C 1E 74");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 3);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // LEGO Batman: Legacy of the Dark Knight
    // inline patch
    if (CHECK_UE(legobatmanlotdk))
    {
        std::string_view pattern("E8 ? ? ? ? 81 3D ? ? ? ? ? ? ? ? 41 BC 7C 01 00 00 0F");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 5);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }

        // For 11 November 2026
        else
        {
            std::string_view pattern2("E8 ? ? ? ? 81 3D ? ? ? ? ? ? ? ? 0F 85");
            auto patchAddress2 = (void*) scanner::GetAddress(exeModule, pattern2, 5);

            if (patchAddress2 != nullptr)
            {
                std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
                patcher::PatchAddress(patchAddress2, &patch);
            }

            _patchResult = patchAddress2 != nullptr;
        }
        return;
    }

    // Halo: Campaign Evolved
    // inline patch
    if (exeName == "halocampaignevolved.exe")
    {
        std::string_view pattern("49 8B C5 81 3D ? ? ? ? ? ? ? ? 74");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 3);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // The Blood of Dawnwalker (+ WinGDK)
    // inline patch
    if (exeName == "dawnwalker.exe" || CHECK_UE(dawnwalker))
    {
        std::string_view pattern("33 D2 E8 ? ? ? ? 81 3D ? ? ? ? ? ? ? ? 0F");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 7);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // SILENT HILL: Townfall
    // inline patch
    if (CHECK_UE(townfall))
    {
        bool allPatched = true;

        // DLSS check
        std::string_view pattern("E8 ? ? ? ? 44 8B C0 E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 13);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
        }
        else
        {
            allPatched = false;
        }

        // Reflex inline patches
        struct PatchEntry
        {
            std::string_view pattern;
            int offset;
        };

        static const PatchEntry patches[] = {
            { "0F 84 ? ? ? ? 81 3D ? ? ? ? ? ? ? ? 0F 85 ? ? ? ? 40 38 79", 6 }, // Reflex check 1
            { "0F 85 ? ? ? ? 81 3D ? ? ? ? ? ? ? ? 0F 85", 6 },                  // Reflex check 2
            { "74 14 81 3D ? ? ? ? ? ? ? ? 75 08", 2 },                          // Reflex check 3
            { "48 8B D9 81 3D ? ? ? ? ? ? ? ? 75", 3 },                          // Reflex check 4
            { "74 16 81 3D ? ? ? ? ? ? ? ? 75", 2 },                             // Reflex check 5
        };

        static const std::vector<BYTE> patchBytes = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };

        for (const auto& entry : patches)
        {
            auto reflexPatchAddress = (void*) scanner::GetAddress(exeModule, entry.pattern, entry.offset);

            if (reflexPatchAddress != nullptr)
            {
                patcher::PatchAddress(reflexPatchAddress, &patchBytes);
            }
            else
            {
                allPatched = false;
            }
        }

        _patchResult = allPatched;
        return;
    }

    // Gears of War: E-Day
    // inline patch
    if (exeName == "goweday-steam.exe")
    {
        std::string_view pattern("33 D2 E8 ? ? ? ? 81 3D ? ? ? ? ? ? ? ? 74");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 7);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Gears of War: E-Day (Xbox / Game Pass)
    // inline patch
    if (exeName == "goweday.exe")
    {
        std::string_view pattern("33 D2 E8 ? ? ? ? 81 3D ? ? ? ? DE 10 00 00 41 BF ? ? ? ? 74");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 7);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Borderlands 4
    // inline patch
    if (exeName == "borderlands4.exe")
    {
        std::string_view pattern("0F B6 C0 81 3D ? ? ? ? ? ? ? ? 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 3);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }

        // The gbx.DLSS.QualityMode handler maps 0 (Native AA) to SetDLSSMode(Off), which disables DLSS, and it
        // returns early while DLSS is disabled, so no later quality change turns it back on. Sending 0 through the
        // mode search like the other values (JNE -> JMP) picks DLAA, the first mode it checks.
        std::string_view dlaaPattern("E8 ? ? ? ? 84 C0 74 ? 85 F6 75 ? 31 FF 31 C9 89 FA");
        auto dlaaAddress = (void*) scanner::GetAddress(exeModule, dlaaPattern, 11);

        if (dlaaAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0xEB };
            patcher::PatchAddress(dlaaAddress, &patch);
        }
        return;
    }

    // Yakuza Kiwami 2
    if (exeName == "yakuzakiwami2_r.exe")
    {
        // Above string "PFXDLSS_GetInterface3_5"
        std::string_view pattern("81 B8 B0 99 00 00 DE 10 00 00 0F 85 ? ? ? ? 48");

        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 10);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Judgment
    if (exeName == "judgment.exe")
    {
        // DLSS check 1
        // Both above strings "PFXDLSS_GetInterface"
        std::string_view pattern("81 B8 18 76 00 00 DE 10 00 00 0F 85 ? ? ? ? 48");

        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 10);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
        }

        // DLSS check 2
        std::string_view pattern2("81 B8 18 76 00 00 DE 10 00 00 75 7A");

        auto patchAddress2 = (void*) scanner::GetAddress(exeModule, pattern2, 10);

        if (patchAddress2 != nullptr)
        {
            std::vector<BYTE> patch2 = { 0x90, 0x90 };
            patcher::PatchAddress(patchAddress2, &patch2);
        }

        _patchResult = patchAddress != nullptr && patchAddress2 != nullptr;
        return;
    }

    // Lost Judgment
    if (exeName == "lostjudgment.exe")
    {
        // DLSS check 1
        // Both above strings "PFXDLSS_GetInterface"
        std::string_view pattern("81 B8 18 76 00 00 DE 10 00 00 0F 85 ? ? ? ? 48 89");

        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 10);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
        }

        // DLSS check 2
        std::string_view pattern2("81 B8 18 76 00 00 DE 10 00 00 75 7E");

        auto patchAddress2 = (void*) scanner::GetAddress(exeModule, pattern2, 10);

        if (patchAddress2 != nullptr)
        {
            std::vector<BYTE> patch2 = { 0x90, 0x90 };
            patcher::PatchAddress(patchAddress2, &patch2);
        }

        _patchResult = patchAddress != nullptr && patchAddress2 != nullptr;
        return;
    }

    // Like a Dragon Gaiden: The Man Who Erased His Name
    if (exeName == "likeadragongaiden.exe")
    {
        // Above string "PFXDLSS_GetInterface3"
        std::string_view pattern("81 B8 C0 81 00 00 DE 10 00 00 0F 85 ? ? ? ? 48 89");

        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 10);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Like a Dragon: Infinite Wealth
    if (exeName == "likeadragon8.exe")
    {
        // Above string "PFXDLSS_GetInterface3"
        std::string_view pattern("81 B8 C0 81 00 00 DE 10 00 00 0F 85 ? ? ? ? 48 89");

        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 10);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Like a Dragon: Pirate Yakuza in Hawaii
    if (exeName == "likeadragonpirates.exe")
    {
        // Above string "PFXDLSS_GetInterface3_5"
        std::string_view pattern("81 B8 A0 99 00 00 DE 10 00 00 0F 85 ? ? ? ? 48 89");

        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 10);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // The Alters
    if (CHECK_UE(thealters))
    {
        std::string_view pattern("84 C0 49 8B C7 74 03 49 8B C6 8B 34 30 E8 ? ? ? ? 84 C0 75");

        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 18);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }

        // For Update 2.0.1
        else
        {
            std::string_view pattern2("41 8B 34 36 E8 ? ? ? ? 84 C0 75");
            auto patchAddress2 = (void*) scanner::GetAddress(exeModule, pattern2, 9);

            if (patchAddress2 != nullptr)
            {
                std::vector<BYTE> patch = { 0x0C, 0x01 };
                patcher::PatchAddress(patchAddress2, &patch);
            }

            _patchResult = patchAddress2 != nullptr;
        }
        return;
    }

    // Ghostrunner
    if (CHECK_UE(ghostrunner))
    {
        std::string_view pattern("75 14 44 88 6F 30");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 0);
        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0xEB };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Amid Evil
    if (CHECK_UE(amidevil))
    {
        std::string_view pattern("48 85 DB 74 08 48 8B CB E8 ? ? ? ? E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 18);
        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Pacific Drive
    if (CHECK_UE(pendriverpro))
    {
        std::string_view pattern("4C 89 75 18 48 85 C9 74 05 E8 ? ? ? ? E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 19);
        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Severed Steel (+ Demo), System Shock (2023), Trepang2, High On Life, Ghostrunner 2, Deadlink, Destroy All Humans!
    // 2 - Reprobed, Supraland Six Inches Under, Deep Rock Galactic, Witchfire, Achilles: Legends Untold, Frozenheim,
    // Loopmancer, Blacktail, The Lord of the Rings: Gollum, Mandragora: Whispers of the Witch Tree, INDIKA, The Lord of
    // the Rings: Return to Moria, VLADiK BRUTAL, Hell Pie, Deliver Us Mars, Postal 4: No Regerts, SPRAWL, Echo Point
    // Nova, Way of the Hunter, Mortal Kombat 1, Ad Infinitum, Sherlock Holmes: The Awakened, Tony Hawk's Pro Skater 3 +
    // 4, Of Ash and Steel, Voidtrain, Alone in the Dark 2024, Like a Dragon: Ishin!, Icarus, Soulstice, Luna Abyss,
    // Aliens: Fireteam Elite 2
    if (CHECK_UE(thankyouverycool) || CHECK_UE(systemreshock) || CHECK_UE(cppfps) || CHECK_UE(oregon) ||
        CHECK_UE(ghostrunner2) || CHECK_UE(deadlink) || CHECK_UE(dh) || CHECK_UE(supralandsiu) || CHECK_UE(fsd) ||
        CHECK_UE(witchfire) || CHECK_UE(achilles) || CHECK_UE(frozenheim) || CHECK_UE(loopmancer) ||
        CHECK_UE(blacktail) || CHECK_UE(tom) || CHECK_UE(man) || CHECK_UE(indika) || CHECK_UE(moria) ||
        CHECK_UE(vladik_brutal) || CHECK_UE(hellpie) || CHECK_UE(deliverusmars) || CHECK_UE(postal4) ||
        CHECK_UE(sprawl) || CHECK_UE(greylock) || CHECK_UE(wayofthehunter) || exeName == "mk12.exe" ||
        CHECK_UE(adinfinitum) || exeName == "shta.exe" || exeName == "thps34.exe" || CHECK_UE(ofashandsteelgame) ||
        CHECK_UE(voidtrain) || CHECK_UE(aloneinthedark) || CHECK_UE(likeadragonishin) || CHECK_UE(icarus) ||
        exeName == "soulstice.exe" || CHECK_UE(lunaabyss) || CHECK_UE(afe2))
    {
        std::string_view pattern("48 89 45 ? 48 85 C9 74 05 E8 ? ? ? ? E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 19);
        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Hogwarts Legacy
    if (exeName == "hogwartslegacy.exe")
    {
        std::string_view pattern("45 8B 3C 8F E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 9);
        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }

        // Pre-DLSS5 update
        else
        {
            std::string_view pattern2("48 89 45 ? 48 85 C9 74 05 E8 ? ? ? ? E8 ? ? ? ? 84 C0 75");
            auto patchAddress2 = (void*) scanner::GetAddress(exeModule, pattern2, 19);

            if (patchAddress2 != nullptr)
            {
                std::vector<BYTE> patch = { 0x0C, 0x01 };
                patcher::PatchAddress(patchAddress2, &patch);
            }

            _patchResult = patchAddress2 != nullptr;
        }
        return;
    }

    // METAL EDEN (+ Demo)
    if (CHECK_UE(metaleden))
    {
        std::string_view pattern("84 C0 49 8B C6 74 03 49 8B C4 8B 34 30 E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 18);
        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // RoboCop: Rogue City
    if (CHECK_UE(robocop))
    {
        // DLSS classic check
        std::string_view patternDLSSCheck("74 03 49 8B C5 46 8B 3C 38 E8 ? ? ? ? 84 C0 75");
        auto patchAddressDLSSCheck = (void*) scanner::GetAddress(exeModule, patternDLSSCheck, 14);

        if (patchAddressDLSSCheck != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddressDLSSCheck, &patch);
        }

        // Show DLSS in game options
        std::string_view patternOptions("E8 ? ? ? ? 84 C0 74 ? E8 ? ? ? ? 84 C0 75 ? 32 C0");
        auto patchAddressOptions = (void*) scanner::GetAddress(exeModule, patternOptions, 0);

        if (patchAddressOptions != nullptr)
        {
            std::vector<BYTE> patch = { 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddressOptions, &patch);
        }

        // XeFG check
        std::string_view patternXeFGCheck("83 F8 03 0F 85 ? ? ? ? E8 ? ? ? ? 84 C0 0F 84");
        auto patchAddressXeFGCheck = (void*) scanner::GetAddress(exeModule, patternXeFGCheck, 14);

        if (patchAddressXeFGCheck != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddressXeFGCheck, &patch);
        }

        _patchResult = patchAddressDLSSCheck != nullptr && patchAddressOptions != nullptr;
        return;
    }

    // NINJA GAIDEN 2 Black, Hell is Us (+ Demo), Brothers: A Tale of Two Sons Remake,Otherskin, The Sinking City
    // Remastered, Chernobylite 2: Exclusion Zone, Commandos: Origins, MindsEye, Frostpunk 2, Celestial Empire, Alien:
    // Rogue Incursion Evolved Edition, Manor Lords, Nobody Wants to Die, Fort Solis, Spirit of the North 2, Tokyo
    // Xtreme Racer/Shutokou Battle, INDUSTRIA 2, REANIMAL (+ Demo), Keeper (+WinGDK PaganIdol exe), Stygian: Outer
    // Gods, Assetto Corsa Rally, SpongeBob SquarePants: Titans of the Tide, Echoes of the End: Enhanced Edition,
    // Supraworld, Solasta II, Carmageddon: Rogue Shift, Half Sword, I Am Jesus Christ, Star Trek: Voyager - Across the
    // Unknown, Grounded 2
    if (CHECK_UE(ninjagaiden2black) || CHECK_UE(hellisus) || CHECK_UE(brothers) || CHECK_UE(otherskin) ||
        CHECK_UE(thesinkingcityremastered) || CHECK_UE(chernobylite2) || CHECK_UE(commandos) || CHECK_UE(mindseye) ||
        CHECK_UE(frostpunk2) || CHECK_UE(china_builder_06) || CHECK_UE(midnight) || CHECK_UE(manorlords) ||
        CHECK_UE(detnoir) || CHECK_UE(sycamore) || CHECK_UE(sotn2) || CHECK_UE(tokyoxtremeracer) ||
        CHECK_UE(industria_2) || exeName == "reanimal.exe" || CHECK_UE(keeper) || CHECK_UE(paganidol) ||
        CHECK_UE(stygian) || exeName == "acr.exe" || CHECK_UE(ghost) || CHECK_UE(thedarken) || CHECK_UE(supraworld) ||
        CHECK_UE(brimstone) || CHECK_UE(carma) || CHECK_UE(halfswordue5) || CHECK_UE(imjch) ||
        CHECK_UE(stvoyagersteam) || CHECK_UE(grounded2steam))
    {
        std::string_view pattern("84 C0 49 8B C7 74 03 49 8B C5 46 8B 34 30 E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 19);
        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Tormented Souls 2
    if (CHECK_UE(tormentedsouls2))
    {
        std::string_view pattern("BA 74 11 00 00 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 5);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // RoboCop: Unfinished Business
    if (CHECK_UE(robocopunfinishedbusiness))
    {
        // Usual DLSS pattern
        std::string_view pattern("84 C0 49 8B C7 74 03 49 8B C5 46 8B 34 30 E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 19);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
        }

        // Show DLSS in game options
        std::string_view pattern2("E8 ? ? ? ? 84 C0 74 ? E8 ? ? ? ? 84 C0 75 ? 32 C0");
        auto patchAddress2 = (void*) scanner::GetAddress(exeModule, pattern2, 0);

        if (patchAddress2 != nullptr)
        {
            std::vector<BYTE> patch = { 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress2, &patch);
        }

        _patchResult = patchAddress != nullptr && patchAddress2 != nullptr;
        return;
    }

    // The Talos Principle: Reawakened
    if (CHECK_UE(talos1))
    {
        std::string_view pattern("84 C0 49 8B C6 74 03 49 8B C4 8B 34 06 E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 18);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Mafia: The Old Country
    if (exeName == "mafiatheoldcountry.exe")
    {
        std::string_view pattern("E8 ? ? ? ? 34 01 0F B6 C0 8B 3C 87 E8 ? ? ? ? 84 C0 0F 84");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 18);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // REMNANT II, Cronos: The New Dawn
    if (CHECK_UE(remnant2) || CHECK_UE(cronos))
    {
        std::string_view pattern("74 03 49 8B C4 46 8B 34 30 E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 14);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // The First Berserker: Khazan, Flintlock: The Siege of Dawn
    if (CHECK_UE(bbq) || CHECK_UE(saltpeter))
    {
        std::string_view pattern("0F 84 ? ? ? ? E8 ? ? ? ? E9 ? ? ? ? E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 21);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Sifu, Chernobylite Enhanced Edition, STAR WARS Jedi: Survivor
    if (CHECK_UE(sifu) || CHECK_UE(chernobylgame) || exeName == "jedisurvivor.exe")
    {
        std::string_view pattern("74 05 E8 ? ? ? ? 45 33 F6 E9 ? ? ? ? E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 20);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Evil West
    if (CHECK_UE(highmoon))
    {
        std::string_view pattern("74 05 E8 ? ? ? ? 4C 8D ? ? ? ? ? EB 52 E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 21);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // SILENT HILL 2 Remake
    if (CHECK_UE(shproto))
    {
        std::string_view pattern("84 C0 49 8B C6 74 03 49 8B C4 46 8B 3C 38 E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 19);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Lords of the Fallen 2023, TEKKEN 8, Layers of Fear (2023), The Thaumaturge, Palworld, The Casting of Frank Stone
    if (CHECK_UE(lotf2) || CHECK_UE(polaris) || CHECK_UE(layersoffear) || CHECK_UE(thethaumaturge) ||
        CHECK_UE(palworld) || CHECK_UE(castingfrankstone))
    {
        std::string_view pattern("84 C0 49 8B C6 74 03 49 8B C5 46 8B 3C 38 E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 19);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // WUCHANG: Fallen Feathers
    if (CHECK_UE(project_plague) || exeName == "project_plague-deck-shipping.exe")
    {
        std::string_view pattern(
            "75 0C E8 ? ? ? ? 84 C0 49 8B C7 74 03 49 8B C6 8B 34 30 89 75 80 E8 ? ? ? ? 84 C0 75");

        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 28);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }

        // For Update 1.7
        else
        {
            std::string_view pattern2("74 03 49 8B C5 46 8B 3C 38 E8 ? ? ? ? 84 C0 75");
            auto patchAddress2 = (void*) scanner::GetAddress(exeModule, pattern2, 14);

            if (patchAddress2 != nullptr)
            {
                std::vector<BYTE> patch = { 0x0C, 0x01 };
                patcher::PatchAddress(patchAddress2, &patch);
            }

            _patchResult = patchAddress2 != nullptr;
        }
        return;
    }

    // Avowed
    if (CHECK_UE(avowed))
    {
        std::string_view pattern("4C 89 AC 24 40 02 00 00 4C 89 B4 24 38 02 00 00 E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 21);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }

        // For 2.0 update - inline patch
        else
        {
            std::string_view pattern2("31 C0 81 3D ? ? ? ? ? ? ? ? 74");
            auto patchAddress2 = (void*) scanner::GetAddress(exeModule, pattern2, 2);

            if (patchAddress2 != nullptr)
            {
                std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
                patcher::PatchAddress(patchAddress2, &patch);
            }

            std::string_view pattern3("34 01 0F B6 C0 81 3D ? ? ? ? ? ? ? ? 75");
            auto patchAddress3 = (void*) scanner::GetAddress(exeModule, pattern3, 5);

            if (patchAddress3 != nullptr)
            {
                std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
                patcher::PatchAddress(patchAddress3, &patch);
            }

            _patchResult = patchAddress2 != nullptr && patchAddress3 != nullptr;
        }
        return;
    }

    // Land of the Vikings
    if (CHECK_UE(vikingoyunu))
    {
        std::string_view pattern("4C 8D ? ? ? ? ? E9 ? ? ? ? E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 17);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Daemon X Machina: Titanic Scion
    if (CHECK_UE(game))
    {
        std::string_view pattern("4C 89 B4 24 38 02 00 00 E8 ? ? ? ? 84 C0 75 09 C6 47 40");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 13);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Vampire: The Masquerade - Bloodlines 2
    if (CHECK_UE(bloodlines2))
    {
        std::string_view pattern("BA 90 12 00 00 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 5);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }

        // Old versions
        else
        {
            std::string_view pattern2("4C 89 B4 24 38 02 00 00 E8 ? ? ? ? 84 C0 75 09 C6 47 40");
            auto patchAddress2 = (void*) scanner::GetAddress(exeModule, pattern2, 13);

            if (patchAddress2 != nullptr)
            {
                std::vector<BYTE> patch = { 0x0C, 0x01 };
                patcher::PatchAddress(patchAddress2, &patch);
            }

            _patchResult = patchAddress2 != nullptr;
        }
        return;
    }

    // MechWarrior 5: Mercenaries
    if (CHECK_UE(mechwarrior))
    {
        std::string_view pattern("4C 8B 6C 24 30 EB 4E E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 12);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Quarantine Zone: The Last Check
    if (CHECK_UE(qzsim))
    {
        std::string_view pattern("45 33 FF 41 8B F7 41 8B 34 36 E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 15);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }

        // For Update 2.0.2.2586
        else
        {
            std::string_view pattern2("41 8B 34 36 E8 ? ? ? ? 84 C0 75");
            auto patchAddress2 = (void*) scanner::GetAddress(exeModule, pattern2, 9);

            if (patchAddress2 != nullptr)
            {
                std::vector<BYTE> patch = { 0x0C, 0x01 };
                patcher::PatchAddress(patchAddress2, &patch);
            }

            _patchResult = patchAddress2 != nullptr;
        }
        return;
    }

    // Assetto Corsa Competizione, Bright Memory Infinite
    if (CHECK_UE(ac2) || CHECK_UE(brightmemoryinfinite))
    {
        std::string_view pattern("C6 47 30 01 E9 ? ? ? ? E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 14);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Tempest Rising, Senua’s Saga: Hellblade II, Until Dawn, Revenge of the Savage Planet, Still Wakes the Deep,
    // Eternal Strands
    if (CHECK_UE(tempest) || CHECK_UE(hellblade2) || CHECK_UE(bates) || CHECK_UE(towers) ||
        exeName == "stillwakesthedeep.exe" || CHECK_UE(eternalstrandssteam))
    {
        std::string_view pattern(
            "49 8B C7 8B 34 30 4C 89 A4 24 78 02 00 00 4C 89 B4 24 38 02 00 00 E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 27);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // SILENT HILL f
    if (CHECK_UE(shf))
    {
        std::string_view pattern("84 C0 49 8B C6 74 03 49 8B C5 8B 3C 38 E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 18);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Riven (2024), Myst (2021)
    if (CHECK_UE(riven) || CHECK_UE(myst))
    {
        // DLSS classic check
        std::string_view patternDLSSCheck1("84 C0 49 8B C6 74 03 49 8B C4 8B 34 30 E8 ? ? ? ? 84 C0 75");
        auto patchAddressDLSSCheck1 = (void*) scanner::GetAddress(exeModule, patternDLSSCheck1, 18);

        if (patchAddressDLSSCheck1 != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddressDLSSCheck1, &patch);
        }

        // DLSS menu string check
        std::string_view patternDLSSCheck2("48 83 EC 28 E8 ? ? ? ? 84 C0 74 5E 48 83 3D");
        auto patchAddressDLSSCheck2 = (void*) scanner::GetAddress(exeModule, patternDLSSCheck2, 9);

        if (patchAddressDLSSCheck2 != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddressDLSSCheck2, &patch);
        }

        _patchResult = patchAddressDLSSCheck1 != nullptr && patchAddressDLSSCheck2 != nullptr;
        return;
    }

    // Chorus, Shadow Warrior 3: Definitive Edition
    if (CHECK_UE(chorus) || exeName == "sw3.exe")
    {
        std::string_view pattern("74 05 E8 ? ? ? ? 0F B6 47 30 E9 ? ? ? ? E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 21);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Supraland, Necromunda: Hired Gun, The Ascent
    if (CHECK_UE(supraland) || CHECK_UE(necromunda) || CHECK_UE(theascent))
    {
        std::string_view pattern("45 33 ED E9 ? ? ? ? E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 13);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Immortals of Aveum
    if (CHECK_UE(immortalsofaveum))
    {
        std::string_view pattern("84 C0 49 8B C7 74 03 49 8B C6 8B 34 30 89 75 80 E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 21);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Deliver Us The Moon
    if (CHECK_UE(moonman))
    {
        std::string_view pattern("74 05 E8 ? ? ? ? 45 33 ED E9 ? ? ? ? E8 ? ? ? ? 84 C0 75 09");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 20);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // RV There Yet?, Windrose, Subnautica 2, Conan Exiles Enhanced, Deep Rock Galactic: Rogue Core
    if (CHECK_UE(ride) || CHECK_UE(windrose) || CHECK_UE(subnautica2) || CHECK_UE(conansandbox) || CHECK_UE(roguecore))
    {
        std::string_view pattern("84 C0 75 05 49 8B F7 EB 02 33 F6 41 8B 34 36 E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 20);

        // Newer Subnautica 2 builds
        if (patchAddress == nullptr)
        {
            std::string_view pattern2("84 C0 74 03 49 8B ? 41 8B 34 36 E8 ? ? ? ? 84 C0 75");
            patchAddress = (void*) scanner::GetAddress(exeModule, pattern2, 16);
        }

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Kena: Bridge of Spirits
    if (CHECK_UE(kena))
    {
        std::string_view pattern("48 8B 4D 40 48 85 C9 74 06 E8 ? ? ? ? 90 E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 20);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Clair Obscur: Expedition 33 (+ GOG)
    if (CHECK_UE(sandfall) || CHECK_UE(sandfallgog))
    {
        std::string_view pattern("84 C0 49 8B C7 74 03 49 8B C5 8B 34 30 E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 18);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }

        // Pre-1.5 update
        else
        {
            std::string_view pattern2("84 C0 49 8B C7 74 03 49 8B C5 46 8B 34 30 E8 ? ? ? ? 84 C0 75");
            auto patchAddress2 = (void*) scanner::GetAddress(exeModule, pattern2, 19);

            if (patchAddress2 != nullptr)
            {
                std::vector<BYTE> patch = { 0x0C, 0x01 };
                patcher::PatchAddress(patchAddress2, &patch);
            }

            _patchResult = patchAddress2 != nullptr;
        }
        return;
    }

    // The Last Caretaker
    if (CHECK_UE(voyagesteam))
    {
        std::string_view pattern("E8 ? ? ? ? 44 8B ? ? ? ? ? BA 24 19 00 00 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 17);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }

        // For Update 6.0
        else
        {
            std::string_view pattern2("BA 54 1B 00 00 84 C0 75");
            auto patchAddress2 = (void*) scanner::GetAddress(exeModule, pattern2, 5);

            if (patchAddress2 != nullptr)
            {
                std::vector<BYTE> patch = { 0x0C, 0x01 };
                patcher::PatchAddress(patchAddress2, &patch);
            }

            _patchResult = patchAddress2 != nullptr;
        }
        return;
    }

    // Fatekeeper
    if (CHECK_UE(slasher))
    {
        std::string_view pattern("E8 ? ? ? ? 44 8B ? ? ? ? ? BA E0 12 00 00 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 17);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Styx: Blades of Greed (+ Demo)
    if (CHECK_UE(styx3))
    {
        std::string_view pattern("33 F6 42 8B 34 3E E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 11);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Ready or Not
    if (exeName == "readyornotsteam-win64-shipping.exe" || exeName == "readyornot-wingdk-shipping.exe")
    {
        std::string_view pattern("84 C0 49 8B C7 74 03 49 8B C5 46 8B 34 30 E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 19);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }

        // For 1.4 update
        else
        {
            std::string_view pattern2("4C 89 B4 24 38 02 00 00 E8 ? ? ? ? 84 C0 75");
            auto patchAddress2 = (void*) scanner::GetAddress(exeModule, pattern2, 13);

            if (patchAddress2 != nullptr)
            {
                std::vector<BYTE> patch = { 0x0C, 0x01 };
                patcher::PatchAddress(patchAddress2, &patch);
            }

            _patchResult = patchAddress2 != nullptr;
        }
        return;
    }

    // ROMEO IS A DEAD MAN
    if (CHECK_UE(sevgame))
    {
        std::string_view pattern("84 C0 49 8B C7 74 03 49 8B C5 46 8B 34 30 E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 19);
        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }

        // For 1.4.000 update
        else
        {
            std::string_view pattern2("44 8B ? ? ? ? ? BA B8 16 00 00 84 C0 75");
            auto patchAddress2 = (void*) scanner::GetAddress(exeModule, pattern2, 12);

            if (patchAddress2 != nullptr)
            {
                std::vector<BYTE> patch = { 0x0C, 0x01 };
                patcher::PatchAddress(patchAddress2, &patch);
            }

            _patchResult = patchAddress2 != nullptr;
        }
        return;
    }

    // High On Life 2 (+ WinGDK), Far Far West, ROUTINE, Samson, VOID/BREAKER, Ranch Simulator
    if (CHECK_UE(highonlife2) || CHECK_UE(farfarwest) || CHECK_UE(routine) || CHECK_UE(cjsteam) ||
        CHECK_UE(voidbreaker) || CHECK_UE(ranch_simulator))
    {
        std::string_view pattern("44 8B ? ? ? ? ? BA ? ? 00 00 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 12);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Dead as Disco
    if (CHECK_UE(pagodasteam))
    {
        std::string_view pattern("49 8B F4 41 8B 34 36 E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 12);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // InZOI
    if (CHECK_UE(inzoi))
    {
        // To prevent it disabling features on other vendors, mainly needed for Streamline/DLSS to work
        std::string_view pattern("48 81 EC 98 00 00 00 80 3D ? ? ? ? 00 0F 85");
        uintptr_t start = 0;
        void* patchAddress = nullptr;
        do
        {
            patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 0, start);
            if (patchAddress != nullptr)
            {
                std::vector<BYTE> patch = { 0xC3 }; // return
                patcher::PatchAddress(patchAddress, &patch);
                start = (uintptr_t) patchAddress;
            }
        } while (patchAddress != nullptr);

        // Unlock all upscalers in the game options
        std::string_view pattern2(
            "48 89 5C 24 ? 55 48 8D 6C 24 ? 48 81 EC ? ? ? ? 48 8B D9 48 8D 15 ? ? ? ? 48 8D 4D ? 41 B0");
        start = 0;
        patchAddress = nullptr;
        do
        {
            patchAddress = (void*) scanner::GetAddress(exeModule, pattern2, 0, start);
            if (patchAddress != nullptr)
            {
                std::vector<BYTE> patch = { 0xB0, 0x01, 0xC3 }; // return true
                patcher::PatchAddress(patchAddress, &patch);
                start = (uintptr_t) patchAddress;
            }
        } while (patchAddress != nullptr);

        // Regular DLSS check
        std::string_view pattern3("E8 ? ? ? ? 84 C0 75 ? C6 47 ? ? E9");
        start = 0;
        patchAddress = nullptr;
        do
        {
            patchAddress = (void*) scanner::GetAddress(exeModule, pattern3, 7, start);
            if (patchAddress != nullptr)
            {
                std::vector<BYTE> patch = { 0xEB };
                patcher::PatchAddress(patchAddress, &patch);
                start = (uintptr_t) patchAddress;
                _patchResult = true;
            }
        } while (patchAddress != nullptr);
        return;
    }

    // Crisol: Theater of Idols (+Demo)
    if (CHECK_UE(crtoiprototype))
    {
        std::string_view pattern("84 C0 49 8B C7 74 03 49 8B C5 46 8B 34 30 E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 19);
        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }

        // For 1.2 update
        else
        {
            std::string_view pattern2("BA 74 11 00 00 84 C0 75");
            auto patchAddress2 = (void*) scanner::GetAddress(exeModule, pattern2, 5);

            if (patchAddress2 != nullptr)
            {
                std::vector<BYTE> patch = { 0x0C, 0x01 };
                patcher::PatchAddress(patchAddress2, &patch);
            }

            _patchResult = patchAddress2 != nullptr;
        }
        return;
    }

    // Gothic 1 Remake
    if (CHECK_UE(g1r))
    {
        std::string_view pattern("44 8B ? ? ? ? ? BA 44 13 00 00 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 12);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }

        // For 1.1 update
        else
        {
            std::string_view pattern2("BA 24 13 00 00 84 C0 75");
            auto patchAddress2 = (void*) scanner::GetAddress(exeModule, pattern2, 5);

            if (patchAddress2 != nullptr)
            {
                std::vector<BYTE> patch = { 0x0C, 0x01 };
                patcher::PatchAddress(patchAddress2, &patch);
            }

            _patchResult = patchAddress2 != nullptr;
        }
        return;
    }

    // Five Nights at Freddy's: Security Breach
    if (CHECK_UE(fnaf9))
    {
        std::string_view pattern("48 89 45 F8 48 85 C9 74 05 E8 ? ? ? ? E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 19);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // DragonSword : Awakening
    if (CHECK_UE(dsclient))
    {
        std::string_view pattern("4C 89 B4 24 28 02 00 00 E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 13);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Enotria: The Last Song
    if (CHECK_UE(enotria))
    {
        std::string_view pattern("84 C0 49 8B C7 74 03 49 8B C5 46 8B 34 30 E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 19);
        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }

        // For 1.010 update
        else
        {
            std::string_view pattern2("BA F4 0E 00 00 84 C0 75");
            auto patchAddress2 = (void*) scanner::GetAddress(exeModule, pattern2, 5);

            if (patchAddress2 != nullptr)
            {
                std::vector<BYTE> patch = { 0x0C, 0x01 };
                patcher::PatchAddress(patchAddress2, &patch);
            }

            _patchResult = patchAddress2 != nullptr;
        }
        return;
    }

    // The Mound: Omen of Cthulhu
    if (CHECK_UE(themound))
    {
        // Regular DLSS check
        std::string_view pattern("BA 74 19 00 00 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 5);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
        }

        // DLSS menu string check
        std::string_view pattern2("0F 8F ? ? ? ? 48 89 5C 24 30 E8 ? ? ? ? 84 C0 0F");
        auto patchAddress2 = (void*) scanner::GetAddress(exeModule, pattern2, 16);

        if (patchAddress2 != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress2, &patch);
        }

        _patchResult = patchAddress != nullptr && patchAddress2 != nullptr;
        return;
    }

    // Beast of Reincarnation
    if (CHECK_UE(beastofreincarnation))
    {
        std::string_view pattern("46 8B 34 30 E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 9);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }

        // For 1.0.8 update
        else
        {
            std::string_view pattern2("BA 60 10 00 00 84 C0 75");
            auto patchAddress2 = (void*) scanner::GetAddress(exeModule, pattern2, 5);

            if (patchAddress2 != nullptr)
            {
                std::vector<BYTE> patch = { 0x0C, 0x01 };
                patcher::PatchAddress(patchAddress2, &patch);
            }

            _patchResult = patchAddress2 != nullptr;
        }
        return;
    }

    // The Sinking City 2
    if (exeName == "thesinkingcity2.exe")
    {
        std::string_view pattern("? E4 1A 00 00 84 C0 75 09");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 5);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Mortal Shell II
    if (CHECK_UE(mortalshell2))
    {
        std::string_view pattern("BA 50 16 00 00 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 5);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // A Plague Tale: Requiem
    // Streamline check patch (DLSS, DLSSG, Reflex)
    if (exeName == "aplaguetalerequiem_x64.exe")
    {
        std::string_view pattern("80 3D ? ? ? ? ? 0F 84 ? ? ? ? 45 33 C0 48 8D 15");
        uintptr_t start = 0;
        void* patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 0, start);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Resonance: A Plague Tale Legacy
    // Streamline check patch (DLSS, DLSSG, Reflex)
    if (exeName == "resonance.exe")
    {
        std::string_view pattern("80 3D ? ? ? ? ? 0F 84 ? ? ? ? 45 33 C0 48 8D 15");
        uintptr_t start = 0;
        void* patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 0, start);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // 1666: Amsterdam
    if (exeName == "1666amsterdam.exe")
    {
        std::string_view pattern("BA 98 16 00 00 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 5);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Breathedge2
    if (CHECK_UE(breathedge2))
    {
        std::string_view pattern("BA B4 13 00 00 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 5);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Crimson Moon
    if (CHECK_UE(crimsonmoonngsteam))
    {
        std::string_view pattern("BA 50 16 00 00 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 5);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Titan Quest II
    if (CHECK_UE(tq2))
    {
        std::string_view pattern("41 8B 34 36 E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 9);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Clive Barker's Hellraiser: Revival
    if (CHECK_UE(hellraiser))
    {
        std::string_view pattern("BA 38 13 00 00 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 5);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Guns of Eschaton
    if (CHECK_UE(gunsofeschaton))
    {
        std::string_view pattern("BA B8 16 00 00 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 5);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Valor Mortis
    if (CHECK_UE(valormortis))
    {
        std::string_view pattern("BA BC 19 00 00 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 5);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Rivage
    if (CHECK_UE(rivage))
    {
        std::string_view pattern("BA B4 13 00 00 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 5);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // EXODUS Demo
    if (CHECK_UE(exodus))
    {
        std::string_view pattern("BA C4 11 00 00 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 5);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // PAYDAY 3
    if (CHECK_UE(payday3))
    {
        std::string_view pattern("46 8B 24 20 E8 ? ? ? ? 84 C0 75");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 9);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Phantom Blade Zero
    if (exeName == "pbz.exe")
    {
        static constexpr std::string_view reflexPattern =
            "E8 ? ? ? ? 84 C0 75 ? C7 05 ? ? ? ? 02 00 00 00 B8 02 00 00 "
            "00 C6 05 ? ? ? ? 01 48 83 C4 28 C3 E8 ? ? ? ? 84 C0 0F 84 ? "
            "? ? ? 48 89 7C 24 20 E8 ? ? ? ? 48 8B F8 48 8B 08 48 8B 51 50";

        static constexpr std::string_view reflexPatternNew =
            "E8 ? ? ? ? 84 C0 75 ? C7 05 ? ? ? ? 02 00 00 00 B8 02 00 00 "
            "00 C6 05 ? ? ? ? 01 48 83 C4 28 C3 E8 ? ? ? ? 84 C0 0F 84 ? "
            "? ? ? 48 89 7C 24 20 E8 ? ? ? ? 48 8B F8 48 8B 08 48 8B 51 58";
        static const std::string_view patterns[] = {
            // DLSS initialization
            "E8 ? ? ? ? 84 C0 75 ? 80 3D ? ? ? ? 05 72 ? 48 8D 15 "
            "? ? ? ? 48 8D 0D ? ? ? ? E8 ? ? ? ? C6 47 40 02",
            // DLSS menu support
            "E8 ? ? ? ? 84 C0 0F 84 ? ? ? ? E8 ? ? ? ? 84 C0 0F 84 ? ? ? ? 48 8B 5C 24 20",
            // Streamline/NGX initialization
            "E8 ? ? ? ? 84 C0 0F 85 ? ? ? ? 48 8B 0D ? ? ? ? 48 89 5C 24 20",
            // DLSSG support
            "E8 ? ? ? ? 84 C0 75 ? C7 05 ? ? ? ? 02 00 00 00 B8 02 00 00 "
            "00 C6 05 ? ? ? ? 01 48 83 C4 28 C3 E8 ? ? ? ? 84 C0 0F 84 ? "
            "? ? ? 48 89 7C 24 20 E8 ? ? ? ? 48 8B F8 48 8B 08 48 8B 51 40",
            // Reflex support
            reflexPattern,
            // FG startup eligibility
            "E8 ? ? ? ? 84 C0 74 ? 45 84 F6 74 ? 39 7D DF 75 ? 41 B7 01 EB ?",
            // FG startup classification
            "E8 ? ? ? ? 84 C0 74 ? 45 84 F6 74 ? 8B 4D DF 83 E9 03 74 ? 83 E9 01",
            // FG startup fallback
            "E8 ? ? ? ? 84 C0 74 ? 45 84 F6 74 ? 40 84 F6 75 ? B3 01 EB ? 32 DB",
            // FG menu support
            "E8 ? ? ? ? 84 C0 0F 84 ? ? ? ? E8 ? ? ? ? 84 C0 0F 84 ? ? ? ? 48 8D 4C 24 20",
            // Applying the FG mode
            "E8 ? ? ? ? 84 C0 74 ? E8 ? ? ? ? 84 C0 74 ? 48 8D 4C 24 20 E8 ? ? ? ?",

        };

        const std::vector<BYTE> patch = { 0x0C, 0x01 };
        bool allPatched = true;
        for (const auto& pattern : patterns)
        {
            auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 5);

            // Phantom Blade Zero: support updated Reflex vtable layout.
            if (patchAddress == nullptr && pattern == reflexPattern)
            {
                patchAddress = (void*) scanner::GetAddress(exeModule, reflexPatternNew, 5);
            }

            if (patchAddress != nullptr)
            {
                patcher::PatchAddress(patchAddress, &patch);
            }
            else
            {
                allPatched = false;
            }
        }

        // DLSS vendor lock CMP
        std::string_view pattern("81 3D ? ? ? ? DE 10 00 00 75 ? B2 01 B1 03 E8 ? ? ? ? 84 C0 74 ?");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 10);
        if (patchAddress != nullptr)
        {
            const std::vector<BYTE> patch = { 0x90, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
        }

        _patchResult = allPatched && patchAddress != nullptr;
        return;
    }

    // FINAL FANTASY XIV Online
    if (exeName == "ffxiv_dx11.exe")
    {
        // cmp 0x10DE ; jnz <non-NVIDIA path>
        // Matches the two vendor gates
        std::string_view patterns[] = {
            "81 BF C0 09 00 00 DE 10 00 00 0F 85", // rdi variant
            "81 BB C0 09 00 00 DE 10 00 00 0F 85"  // rbx variant
        };

        // 6-byte NOP (66 0F 1F 44 00 00) replaces the 6-byte jnz (0F 85 rel32),
        // so execution always falls through to the NVIDIA path.
        std::vector<BYTE> patch = { 0x66, 0x0F, 0x1F, 0x44, 0x00, 0x00 };

        int patched = 0;
        for (auto pattern : patterns)
        {
            auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 10);

            if (patchAddress != nullptr)
            {
                patcher::PatchAddress(patchAddress, &patch);
                patched++;
            }
        }

        _patchResult = (patched == 2);
        return;
    }

    // Marvel's Spider-Man 2 (Nixxes)
    // NxUpscaler only asks Streamline for DLSS ("SL DLSS support") when GetGpuVendor() == 3 (NVIDIA).
    // DLSS-G and Reflex are not vendor gated, they only depend on the Streamline feature checks.
    if (exeName == "spider-man2.exe")
    {
        // call [rdx+A8h] (GetGpuVendor); cmp eax, 3; jne ...; lea rcx, [r15+C0h]
        std::string_view pattern("FF 92 A8 00 00 00 83 F8 03 0F 85 ? ? ? ? 49 8D 8F C0 00 00 00");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 6);

        if (patchAddress != nullptr)
        {
            // cmp eax, 3 -> cmp eax, eax; nop
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // The Last of Us Part II Remastered (Nixxes)
    // DLSS check is vendor locked, but DLSSG and Reflex already work with Streamline spoofing
    if (exeName == "tlou-ii.exe" || exeName == "tlou-ii-l.exe")
    {
        std::string_view pattern("FF 92 A8 00 00 00 45 33 E4 83 F8 03");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 9);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Horizon Forbidden West Complete Edition (Nixxes)
    // DLSS check is vendor locked, but DLSSG and Reflex already work with Streamline spoofing
    if (exeName == "horizonforbiddenwest.exe")
    {
        std::string_view pattern("FF 90 98 00 00 00 83 F8 03 0F 85 ? ? ? ? 4C 89 BC 24 C0 01 00 00");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 6);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Ghost of Tsushima DIRECTOR'S CUT (Nixxes)
    // DLSS check is vendor locked, but DLSSG and Reflex already work with Streamline spoofing
    if (exeName == "ghostoftsushima.exe")
    {
        std::string_view pattern("FF 92 A0 00 00 00 45 33 F6 83 F8 03");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 9);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Ratchet & Clank: Rift Apart (Nixxes)
    // DLSS check is vendor locked, but DLSSG and Reflex already work with Streamline spoofing
    if (exeName == "riftapart.exe")
    {
        std::string_view pattern("FF 92 98 00 00 00 45 33 E4 83 F8 03");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 9);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Horizon Zero Dawn Remastered (Nixxes)
    // DLSS check is vendor locked, but DLSSG and Reflex already work with Streamline spoofing
    if (exeName == "horizonzerodawnremastered.exe")
    {
        std::string_view pattern("FF 90 A0 00 00 00 45 33 F6 83 F8 03");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 9);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Marvel’s Spider-Man Remastered, Marvel's Spider-Man: Miles Morales (Nixxes)
    // DLSS check is vendor locked, but DLSSG and Reflex already work with Streamline spoofing
    if (exeName == "spider-man.exe" || exeName == "milesmorales.exe")
    {
        std::string_view pattern("FF 92 98 00 00 00 45 33 E4 83 F8 03");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 9);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // DEATH STRANDING 2: ON THE BEACH (Nixxes)
    // DLSS check is vendor locked, but DLSSG and Reflex already work with Streamline spoofing
    if (exeName == "ds2.exe")
    {
        std::string_view pattern("FF 90 A8 00 00 00 45 33 F6 83 F8 03");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 9);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Enshrouded
    // cmp 10DE right above "[graphics] Skipping DLSS on non-Nvidia GPU"
    if (exeName == "enshrouded.exe")
    {
        std::string_view pattern("? ? ? ? ? DE 10 00 00 74 ? 0F");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 9);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0xEB };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // DOOM Eternal
    // just nops a line for main game exe
    if (exeName == "doometernalx64vk.exe")
    {
        std::string_view pattern("80 3D ? ? ? ? ? 66 C7 05 "
                                 "? ? ? ? ? ? 48 C7 05 ? "
                                 "? ? ? ? ? ? ? 0F 84 ? "
                                 "? ? ? 80 3D ? ? ? ? ? "
                                 "0F 84 ? ? ? ? 48 8B ? ? " // aiming at 0F 84
                                 "? ? ? 48 8D");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 40);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // DOOM Eternal - Sandbox
    // nops a line for sandbox exe
    if (exeName == "doomsandbox64vk.exe")
    {
        std::string_view pattern("48 C7 05 ? ? ? ? ? ? ? "
                                 "? 0F 84 ? ? ? ? 80 3D ? "
                                 "? ? ? ? 0F 84 ? ? ? ? "
                                 "48 8B ? ? ? ? ? 48 8D");
        auto patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 24);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // DOOM: The Dark Ages
    // Bypasses the Streamline vendor != NVIDIA gate and the two UI upscaler dropdown vendor checks
    if (exeName == "doomthedarkages.exe")
    {
        // Gate 1: Streamline init vendor check (`cmp [rip+vendorEnum], 1; je +rel8` -> `jmp +rel8`)
        std::string_view patternStreamlineGate(
            "83 3D ? ? ? ? 01 74 ? 0F B6 0D ? ? ? ? 48 8B 05 ? ? ? ? 39 58 08 0F 45 CB 88 0D ? ? ? ?");
        auto patchAddrStreamlineGate = (void*) scanner::GetAddress(exeModule, patternStreamlineGate, 7);

        // Gate 2A: UI upscaler dropdown DLSS vendor check #1 (`cmp rbp, 1; jne +rel8` -> `nop; nop`)
        std::string_view patternDropdown1(
            "4C 8B 7C 24 ? 4D 03 FE 49 83 7F 20 02 75 06 48 83 FD 01 75 ? 8B 43 0C 39 43 08");
        auto patchAddrDropdown1 = (void*) scanner::GetAddress(exeModule, patternDropdown1, 19);

        // Gate 2B: UI upscaler dropdown DLSS vendor check #2 (`cmp rbp, 1; jne +rel8` -> `nop; nop`)
        std::string_view patternDropdown2("4C 8B 7C 24 ? 4D 03 FE 49 8B 47 20 48 83 F8 02 75 08 48 83 FD 01 75 ? EB 06 "
                                          "48 83 F8 05 74 ? 8B 43 0C 39 43 08");
        auto patchAddrDropdown2 = (void*) scanner::GetAddress(exeModule, patternDropdown2, 22);

        if (patchAddrStreamlineGate != nullptr && patchAddrDropdown1 != nullptr && patchAddrDropdown2 != nullptr)
        {
            std::vector<BYTE> patchGate1 = { 0xEB };
            patcher::PatchAddress(patchAddrStreamlineGate, &patchGate1);

            std::vector<BYTE> patchGate2 = { 0x90, 0x90 };
            patcher::PatchAddress(patchAddrDropdown1, &patchGate2);
            patcher::PatchAddress(patchAddrDropdown2, &patchGate2);

            _patchResult = true;
        }
        return;
    }

    // Lego Builder's Journey
    // Patching Nvidia name to enable DLSS on Turkish locale
    if (exeName == "builder's journey.exe")
    {
        auto unityPlayerModule = GetModuleHandleA("UnityPlayer.dll");
        if (unityPlayerModule != nullptr)
        {
            std::string_view pattern("41 54 49 00 4E 56 49 44 49 41");
            auto patchAddress = (void*) scanner::GetAddressFromWholeModule(unityPlayerModule, pattern, 5);
            if (patchAddress != nullptr)
            {
                std::vector<BYTE> patch = { 0x76, 0x69, 0x64, 0x69, 0x61 };
                patcher::PatchAddress(patchAddress, &patch);

                // Don't set patch result to true since this is only a workaround for Turkish locale
                // not an actual DLSS check patch
                _patchResult = false;
            }
        }
        return;
    }

    // Slitterhead
    // Flips two FSR3 cvar defaults: UseNativeDX12 0 -> 1 and UseRHI 1 -> 0
    // Required for working FSR3 inputs due to hardcoded RHI check
    if (CHECK_UE(yks))
    {
        // Patch 1: r.FidelityFX.FSR3.UseNativeDX12 default
        // (`xor r8d, r8d; mov [rsp+20h], 4` -> `mov r8d, 1; and [rsp+20h], 0`)
        std::string_view patternUseNativeDX12("45 33 C0 C7 44 24 20 04 00 00 00 48 8D 15 08 53 F5 04 FF 50 18");
        auto patchAddrUseNativeDX12 = (void*) scanner::GetAddress(exeModule, patternUseNativeDX12, 0);

        // Patch 2: r.FidelityFX.FSR3.UseRHI default (`mov r8d, 1` -> `mov r8d, 0`)
        std::string_view patternUseRHI("41 B8 01 00 00 00 C7 44 24 20 04 00 00 00 48 8D 15 5D 4E F5 04 FF 50 18");
        auto patchAddrUseRHI = (void*) scanner::GetAddress(exeModule, patternUseRHI, 2);

        if (patchAddrUseNativeDX12 != nullptr && patchAddrUseRHI != nullptr)
        {
            std::vector<BYTE> patchUseNativeDX12 = { 0x41, 0xB8, 0x01, 0x00, 0x00, 0x00, 0x83, 0x64, 0x24, 0x20, 0x00 };
            patcher::PatchAddress(patchAddrUseNativeDX12, &patchUseNativeDX12);

            std::vector<BYTE> patchUseRHI = { 0x00 };
            patcher::PatchAddress(patchAddrUseRHI, &patchUseRHI);

            _patchResult = true;
        }
        return;
    }

    // Final Fantasy XVI
    if (exeName == "ffxvi.exe")
    {
        bool patched = false;

        // 2a. Vendor ID gatecheck (sub_7FF62BDBA3B0, +0xA2A3C2):
        // 81 FA DE 10 00 00       cmp edx, 0x10DE
        // 0F 85 8F 00 00 00       jne +0x8F        <-- NOP (6 bytes)
        // 45 84 C9                test r9b, r9b
        std::string_view vendorPattern("81 FA DE 10 00 00 0F 85 ? ? ? ? 45 84 C9 0F 85 ? ? ? ? 48 8B 99");
        auto vendorPatchAddr = (void*) scanner::GetAddress(exeModule, vendorPattern, 6);

        if (vendorPatchAddr != nullptr)
        {
            std::vector<BYTE> patch = { 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(vendorPatchAddr, &patch);
            patched = true;
        }

        // 2b. sl.interposer.dll NVIDIA signature check - optional (sub_7FF62BD93BA4, +0xA03D05):
        // 48 8D 4D C0             lea rcx, [rbp-0x40]
        // E8 ?? ?? ?? ??          call VerifyNvidiaSignature
        // 84 C0                   test al, al
        // 74 A9                   je fail          <-- NOP (2 bytes)
        std::string_view sigPattern("48 8D 4D C0 E8 ? ? ? ? 84 C0 74 ? 48 8D 4D C0 FF 15 ? ? ? ? 48 89 43 48 48 85 C0");
        auto sigPatchAddr = (void*) scanner::GetAddress(exeModule, sigPattern, 11);

        if (sigPatchAddr != nullptr)
        {
            std::vector<BYTE> patch = { 0x90, 0x90 };
            patcher::PatchAddress(sigPatchAddr, &patch);
            patched = true;
        }

        // 2c. Skip AGS D3D12CreateDevice so Streamline creates the device instead (sub_7FF62BDB7444, +0xA27572):
        // Avoids the crash on boot when game detects AMD device
        // 48 8B 8F F0 12 00 00    mov rcx, [rdi+0x12F0]
        // 48 85 C9                test rcx, rcx          <-- patch to: 48 31 C9 (xor rcx, rcx -> ZF=1)
        // 0F 84 83 00 00 00       je +0x83               (always jumps to 0x7FF62BDB7605)
        std::string_view agsPattern("48 8B 8F F0 12 00 00 48 85 C9 0F 84 ? ? ? ? 48 8B 87 A0 0D 00 00");
        auto agsPatchAddr = (void*) scanner::GetAddress(exeModule, agsPattern, 7);

        if (agsPatchAddr != nullptr)
        {
            // xor rcx, rcx (rcx is dead on the taken branch to 0x7FF62BDB7605)
            std::vector<BYTE> patch = { 0x48, 0x31, 0xC9 };
            patcher::PatchAddress(agsPatchAddr, &patch);
            patched = true;
        }

        // 1. slIsFeatureSupported result flags (sub_7FF62BD95294, +0xA05365):
        // 40 32 F6                xor sil, sil
        // 0F B6 47 08             movzx eax, byte ptr [rdi+0x8]
        // 0F BA F0 02             btr eax, 2
        // 0F B6 C8                movzx ecx, al
        // 40 0F B6 C6             movzx eax, sil   <-- patch here (6 bytes): or ecx, 7; nop; nop; nop
        std::string_view featurePattern(
            "40 32 F6 0F B6 47 08 0F BA F0 02 0F B6 C8 40 0F B6 C6 0B C8 0F BA F1 03 88 4F 08");
        auto featurePatchAddr = (void*) scanner::GetAddress(exeModule, featurePattern, 14);

        if (featurePatchAddr != nullptr)
        {
            // or ecx, 7 (bit 0 = DLSS, bit 1 = DLSS-G, bit 2 = Reflex) + 3x nop
            std::vector<BYTE> patch = { 0x83, 0xC9, 0x07, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(featurePatchAddr, &patch);
            patched = true;
        }

        _patchResult = patched;
        return;
    }

    // Jurassic World Evolution 2
    if (exeName == "jwe2.exe")
    {
        std::string_view pattern("E8 ? ? ? ? 81 BC 24 60 04 00 00 DE 10 00 00");
        auto patchAddress = (void*) scanner::GetAddressFromWholeModule(exeModule, pattern, 16);
        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x90, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Jurassic World Evolution 3
    if (exeName == "jwe3.exe")
    {
        std::string_view pattern("81 BD C0 03 00 00 02 10 00 00");
        auto patchAddress = (void*) scanner::GetAddressFromWholeModule(exeModule, pattern, 10);
        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Red Dead Redemption 2
    if (exeName == "rdr2.exe")
    {
        // DLSS, vendor gate called before NGX init, cmp vendor, 2 -> cmp al, al
        std::string_view patternDLSS("48 85 C0 74 0A 80 B8 D9 1C 00 00 02 0F 94 C3");
        auto patchAddressDLSS = (void*) scanner::GetAddress(exeModule, patternDLSS, 5);

        if (patchAddressDLSS != nullptr)
        {
            std::vector<BYTE> patch = { 0x38, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddressDLSS, &patch);
        }

        // Reflex, vendor check in Reflex init (NvLowLatencyVk on Vulkan, NvAPI on DX12)
        std::string_view patternReflex("80 B9 D9 1C 00 00 02 0F 85 ? ? ? ?");
        auto patchAddressReflex = (void*) scanner::GetAddress(exeModule, patternReflex, 7);

        if (patchAddressReflex != nullptr)
        {
            std::vector<BYTE> patch = { 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddressReflex, &patch);
        }

        // NvAPI init, vendor id 0x10DE check, DX12 Reflex disables itself without NvAPI
        std::string_view patternNvApi("81 B9 00 01 00 00 DE 10 00 00 48 8B D9 0F 85");
        auto patchAddressNvApi = (void*) scanner::GetAddress(exeModule, patternNvApi, 13);

        if (patchAddressNvApi != nullptr)
        {
            std::vector<BYTE> patch = { 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddressNvApi, &patch);
        }

        // Settings menu "is NVIDIA" condition, cmp vendor, 2 -> cmp al, al
        std::string_view patternMenu("33 C0 80 B8 D9 1C 00 00 02 0F 94 C0 48 83 C4 20 5B C3");
        auto patchAddressMenu = (void*) scanner::GetAddress(exeModule, patternMenu, 2);

        if (patchAddressMenu != nullptr)
        {
            std::vector<BYTE> patch = { 0x38, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddressMenu, &patch);
        }
        _patchResult = patchAddressDLSS != nullptr && patchAddressReflex != nullptr && patchAddressNvApi != nullptr &&
                       patchAddressMenu != nullptr;
        return;
    }
}

// DLSSG / Extra
static void CheckForDLSSGPatch(const std::string& exeName, HMODULE exeModule)
{

    // DLSSG / Extra

    // FSR's swapchain override, Palworld
    //
    // The game forces DLSSG off while r.FidelityFX.FI.OverrideSwapChainDX12 is on, and without an Nvidia GPU it saves
    // it as on. No return, the DLSSG patch below is needed too
    if (CHECK_UE(palworld))
    {
        // Don't force DLSSG off, Streamline gets the swapchain either way
        std::string_view patternCheck("0F B6 DB 85 C0 41 0F 45 DF");
        auto patchAddressCheck = (void*) scanner::GetAddress(exeModule, patternCheck, 5);

        if (patchAddressCheck != nullptr)
        {
            // cmovne ebx, r15d
            std::vector<BYTE> patch = { 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddressCheck, &patch);
        }

        // Save it as off like with Nvidia, it's read on the next launch
        std::string_view patternConfig("40 80 F7 01 C6 45 ? 00 4C 8D 35");
        auto patchAddressConfig = (void*) scanner::GetAddress(exeModule, patternConfig, 0);

        if (patchAddressConfig != nullptr)
        {
            // xor dil, 1 -> xor dil, dil
            std::vector<BYTE> patch = { 0x40, 0x30, 0xFF, 0x90 };
            patcher::PatchAddress(patchAddressConfig, &patch);
        }
    }

    // DLSSG
    //
    // The Talos Principle 2, Hell is Us (+ Demo), Robocop: Rogue City, Supraworld, The Talos Principle Reawakened,
    // REMNANT II , The Elder Scrolls IV: Oblivion Remastered, Tokyo Xtreme Racer/Shutokou Battle, Titan Quest II, 171,
    // Still Wakes the Deep, WUCHANG: Fallen Feathers, RoboCop: Unfinished Business, Forgive me Father 2, Metal Eden (+
    // Demo), Enotria: The Last Song, Bloom&Rage, The Alters, Ready or Not, VOID/BREAKER, SILENT HILL 2 Remake, NINJA
    // GAIDEN 2 Black, Flintlock: The Siege of Dawn, , Eternal Strands, Lost Soul Aside, Cronos: The New Dawn, Daemon X
    // Machina: Titanic Scion, Deadzone Rogue, The Sinking City Remastered, Chernobylite 2: Exclusion Zone, Tempest
    // Rising, MindsEye, Crisol: Theater of Idols (+ Demo), Frostpunk 2, Senua’s Saga: Hellblade II, Celestial Empire,
    // Alien: Rogue Incursion Evolved Edition, Until Dawn, Immortals of Aveum, Fort Solis, Postal 4: No Regerts, Spirit
    // of the North 2, INDUSTRIA 2, REANIMAL (+ Demo), The Casting of Frank Stone, Echoes of the End: Enhanced Edition,
    // Palworld, Quarantine Zone: The Last Check, Half Sword, InZOI
    if (CHECK_UE(talos2) || CHECK_UE(hellisus) || CHECK_UE(robocop) || CHECK_UE(supraworld) || CHECK_UE(talos1) ||
        CHECK_UE(remnant2) || CHECK_UE(oblivionremastered) || CHECK_UE(tokyoxtremeracer) || CHECK_UE(tq2) ||
        CHECK_UE(bgg) || exeName == "stillwakesthedeep.exe" || CHECK_UE(project_plague) ||
        CHECK_UE(robocopunfinishedbusiness) || exeName == "bloom&rage.exe" || CHECK_UE(fmf2) || CHECK_UE(metaleden) ||
        CHECK_UE(enotria) || CHECK_UE(thealters) || exeName == "readyornotsteam-win64-shipping.exe" ||
        exeName == "readyornot-wingdk-shipping.exe" || CHECK_UE(voidbreaker) || CHECK_UE(shproto) ||
        CHECK_UE(ninjagaiden2black) || CHECK_UE(saltpeter) || CHECK_UE(eternalstrandssteam) ||
        CHECK_UE(projectlsasteam) || CHECK_UE(cronos) || CHECK_UE(game) || CHECK_UE(deadzonesteam) ||
        CHECK_UE(thesinkingcityremastered) || CHECK_UE(chernobylite2) || CHECK_UE(tempest) || CHECK_UE(mindseye) ||
        CHECK_UE(crtoiprototype) || CHECK_UE(frostpunk2) || CHECK_UE(hellblade2) || CHECK_UE(china_builder_06) ||
        CHECK_UE(midnight) || CHECK_UE(bates) || CHECK_UE(immortalsofaveum) || CHECK_UE(sycamore) ||
        CHECK_UE(postal4) || CHECK_UE(sotn2) || CHECK_UE(industria_2) || exeName == "reanimal.exe" ||
        CHECK_UE(castingfrankstone) || CHECK_UE(thedarken) || CHECK_UE(palworld) || CHECK_UE(qzsim) ||
        CHECK_UE(halfswordue5) || CHECK_UE(inzoi))

    // 10 lines of games per pattern should be enough before it gets messy, keep adding to the new section below

    {
        std::string_view pattern("75 ? C7 05 ? ? ? ? 02 00 00 00 B8 02 00 00 00");
        uintptr_t start = 0;
        void* patchAddress = nullptr;
        do
        {
            patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 0, start);
            if (patchAddress != nullptr)
            {
                std::vector<BYTE> patch = { 0xEB };
                patcher::PatchAddress(patchAddress, &patch);
                start = (uintptr_t) patchAddress;
            }
        } while (patchAddress != nullptr);
        return;
    }

    // DLSSG
    //
    // Keeper (+WinGDK PaganIdol exe), Vampire: The Masquerade - Bloodlines 2, Stygian: Outer Gods, The Last Caretaker,
    // Assetto Corsa Rally, SpongeBob SquarePants: Titans of the Tide, Styx: Blades of Greed (+ Demo), ROMEO IS A DEAD
    // MAN, High On Life 2, Far Far West, Solasta II, I Am Jesus Christ, Samson, Star Trek: Voyager - Across the
    // Unknown, Super Meat Boy 3D, Dead as Disco, Conan Exiles Enhanced, Deep Rock Galactic: Rogue Core, Grounded 2,
    // Fatekeeper, Gothic 1 Remake, The Sinking City 2, DragonSword : Awakening, The Mound: Omen of Cthulhu, 1666:
    // Amsterdam, Breathedge 2, Crimson Moon, RuneScape: Dragonwilds, Clive Barker's Hellraiser: Revival, Guns of
    // Eschaton, EXODUS Demo, Ranch Simulator
    if (CHECK_UE(keeper) || CHECK_UE(paganidol) || CHECK_UE(bloodlines2) || CHECK_UE(stygian) ||
        CHECK_UE(voyagesteam) || exeName == "acr.exe" || CHECK_UE(ghost) || CHECK_UE(styx3) || CHECK_UE(sevgame) ||
        CHECK_UE(highonlife2) || CHECK_UE(farfarwest) || CHECK_UE(brimstone) || CHECK_UE(imjch) || CHECK_UE(cjsteam) ||
        CHECK_UE(stvoyagersteam) || CHECK_UE(smb) || CHECK_UE(pagodasteam) || CHECK_UE(conansandbox) ||
        CHECK_UE(roguecore) || CHECK_UE(grounded2steam) || CHECK_UE(slasher) || CHECK_UE(g1r) ||
        exeName == "thesinkingcity2.exe" || CHECK_UE(dsclient) || CHECK_UE(themound) ||
        exeName == "1666amsterdam.exe" || CHECK_UE(breathedge2) || CHECK_UE(crimsonmoonngsteam) ||
        CHECK_UE(rsdragonwilds) || CHECK_UE(hellraiser) || CHECK_UE(gunsofeschaton) || CHECK_UE(exodus) ||
        CHECK_UE(ranch_simulator))
    {
        std::string_view pattern("75 ? C7 05 ? ? ? ? 02 00 00 00 B8 02 00 00 00");
        uintptr_t start = 0;
        void* patchAddress = nullptr;
        do
        {
            patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 0, start);
            if (patchAddress != nullptr)
            {
                std::vector<BYTE> patch = { 0xEB };
                patcher::PatchAddress(patchAddress, &patch);
                start = (uintptr_t) patchAddress;
            }
        } while (patchAddress != nullptr);
        return;
    }

    // DLSSG, Subnautica 2
    if (CHECK_UE(subnautica2))
    {
        // Regular SL patch
        std::string_view pattern1("75 ? C7 05 ? ? ? ? 02 00 00 00 B8 02 00 00 00");
        uintptr_t start = 0;
        void* patchAddress = nullptr;
        do
        {
            patchAddress = (void*) scanner::GetAddress(exeModule, pattern1, 0, start);
            if (patchAddress != nullptr)
            {
                std::vector<BYTE> patch = { 0xEB };
                patcher::PatchAddress(patchAddress, &patch);
                start = (uintptr_t) patchAddress;
            }
        } while (patchAddress != nullptr);

        // Skip over isAMD inside SL plugin, likely related to usage of an old plugin
        std::string_view pattern2("E8 ? ? ? ? 84 C0 74 ? 80 3D ? ? ? ? ? 0F 82 ? ? ? ? 48 8D 15 ? ? ? ? 48 8D 0D ? ? ? "
                                  "? E8 ? ? ? ? E9 ? ? ? ? 48 89 9C 24");
        start = 0;
        patchAddress = nullptr;
        do
        {
            patchAddress = (void*) scanner::GetAddress(exeModule, pattern2, 0, start);
            if (patchAddress != nullptr)
            {
                std::vector<BYTE> patch = { 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
                patcher::PatchAddress(patchAddress, &patch);
                start = (uintptr_t) patchAddress;
            }
        } while (patchAddress != nullptr);

        // Always show FG in the game settings, for Intel because the game only checks for Nvidia and AMD
        std::string_view pattern3("40 53 48 83 EC ? 48 8B 89 ? ? ? ? E8 ? ? ? ? 3C");
        patchAddress = (void*) scanner::GetAddress(exeModule, pattern3, 0);

        // Newer builds
        if (patchAddress == nullptr)
        {
            std::string_view pattern3b(
                "48 83 EC ? 48 8B 89 ? ? ? ? E8 ? ? ? ? 3C ? 75 ? E8 ? ? ? ? 84 C0 B9 01 00 00 00 "
                "BA 04 00 00 00");
            patchAddress = (void*) scanner::GetAddress(exeModule, pattern3b, 0);
        }

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0xB0, 0x00, 0xC3 }; // return false
            patcher::PatchAddress(patchAddress, &patch);
        }

        // Skip matches that start inside a REX-prefixed instruction (e.g. 49 8B DD in engine code of newer builds)
        std::string_view pattern4("8B DD 65 48 8B 04 25");
        start = 0;
        do
        {
            patchAddress = (void*) scanner::GetAddress(exeModule, pattern4, 0, start);
            if (patchAddress != nullptr)
            {
                BYTE prev = *((BYTE*) patchAddress - 1);
                if (prev < 0x40 || prev > 0x4F)
                {
                    std::vector<BYTE> patch = { 0x90, 0x90 };
                    patcher::PatchAddress(patchAddress, &patch);
                    break;
                }
                start = (uintptr_t) patchAddress + 1;
            }
        } while (patchAddress != nullptr);
        return;
    }

    // DLSSG
    // Deep Rock Galactic, Black Myth: Wukong, Lords of the Fallen 2023
    if (CHECK_UE(fsd) || CHECK_UE(b1) || CHECK_UE(lotf2))
    {
        std::string_view pattern2("75 ? B9 ? ? ? ? C6 05 ? ? ? ? ? 89 0D");
        auto patchAddress2 = (void*) scanner::GetAddress(exeModule, pattern2, 0);

        if (patchAddress2 != nullptr)
        {
            std::vector<BYTE> patch = { 0xEB };
            patcher::PatchAddress(patchAddress2, &patch);
        }
        return;
    }

    // DLSSG
    // Banishers: Ghosts of New Eden, Jusant
    if (CHECK_UE(banishers) || CHECK_UE(asc))
    {
        //// Makes the game always tag resources, this means that DLSSG inputs work but Nukem's mod doesn't
        // std::string_view pattern2("48 83 EC ? E8 ? ? ? ? 84 C0 75 ? 48 83 C4 ? C3 65 48 8B 04 25 ? ? ? ? BA");
        // auto patchAddress2 = (void*) scanner::GetAddress(exeModule, pattern2, 11);

        // if (patchAddress2 != nullptr)
        //{
        //     std::vector<BYTE> patch = { 0x90, 0x90 };
        //     patcher::PatchAddress(patchAddress2, &patch);
        // }

        // DLSSG check
        // inline patch
        std::string_view patternDLSSGCheck1(
            "80 3D ? ? ? ? ? 74 09 80 3D ? ? ? ? ? 74 30 80 3D ? ? ? ? ? 75 27 81 3D ? ? ? ? ? ? ? ? 75 1B 80 3D ? ? ? "
            "? ? 74 12 80 3D ? ? ? ? ? 74 09 48 83 C4 28 E9 ? ? ? ? 32 C0 48 83 C4 28");
        auto patchAddressDLSSGCheck1 = (void*) scanner::GetAddress(exeModule, patternDLSSGCheck1, 27);

        if (patchAddressDLSSGCheck1 != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddressDLSSGCheck1, &patch);
        }
        return;
    }

    // Disable dilated MVs, Palworld
    if (CHECK_UE(palworld))
    {
        std::string_view pattern2("83 FE ? 0F B6 C8");
        auto patchAddress2 = (void*) scanner::GetAddress(exeModule, pattern2, 2);

        if (patchAddress2 != nullptr)
        {
            std::vector<BYTE> patch = { 0x00 };
            patcher::PatchAddress(patchAddress2, &patch);
        }
        return;
    }

    // DLSSG
    //
    // Witchfire, Ghostrunner 2, Deliver Us Mars, Layers of Fear (2023), The Thaumaturge, The Midnight Walk, Windrose,
    // PAYDAY 3
    if (CHECK_UE(witchfire) || CHECK_UE(ghostrunner2) || CHECK_UE(deliverusmars) || CHECK_UE(layersoffear) ||
        CHECK_UE(thethaumaturge) || CHECK_UE(themidnightwalk) || CHECK_UE(windrose) || CHECK_UE(payday3))
    {
        std::string_view pattern(
            "80 3D ? ? ? ? ? 74 0D 80 3D ? ? ? ? ? 0F 84 ? ? ? ? 80 3D ? ? ? ? ? 0F 85 ? ? ? ? E8 ? ? ? ? 84 C0 75");
        uintptr_t start = 0;
        void* patchAddress = nullptr;
        do
        {
            patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 40, start);
            if (patchAddress != nullptr)
            {
                std::vector<BYTE> patch = { 0x0C, 0x01 };
                patcher::PatchAddress(patchAddress, &patch);
                start = (uintptr_t) patchAddress + 34;
            }
        } while (patchAddress != nullptr);
        return;
    }

    // DLSSG, The First Berserker: Khazan
    if (CHECK_UE(bbq))
    {
        std::string_view pattern("75 ? C7 05 ? ? ? ? ? ? ? ? C6 05 ? ? ? ? ? B8 02 00 00 00");
        uintptr_t start = 0;
        void* patchAddress = nullptr;
        do
        {
            patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 0, start);
            if (patchAddress != nullptr)
            {
                std::vector<BYTE> patch = { 0xEB };
                patcher::PatchAddress(patchAddress, &patch);
                start = (uintptr_t) patchAddress + 24;
            }
        } while (patchAddress != nullptr);
        return;
    }

    // DLSSG, EVERSPACE 2
    // inline patch
    if (CHECK_UE(es2))
    {
        // DLSSG, Deep DVC
        std::string_view patternDLSSGCheck1("81 3D ? ? ? ? ? ? ? ? 0F 85 ? ? ? ? E8 ? ? ? ? 84 C0");
        auto patchAddressDLSSGCheck1 = (void*) scanner::GetAddress(exeModule, patternDLSSGCheck1, 0);

        if (patchAddressDLSSGCheck1 != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddressDLSSGCheck1, &patch);
        }

        // Reflex
        std::string_view patternDLSSGCheck2("81 3D ? ? ? ? ? ? ? ? 75 78 E8 ? ? ? ? 84 C0");
        auto patchAddressDLSSGCheck2 = (void*) scanner::GetAddress(exeModule, patternDLSSGCheck2, 0);

        if (patchAddressDLSSGCheck2 != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddressDLSSGCheck2, &patch);
        }

        // Late Warp
        std::string_view patternDLSSGCheck3("81 3D ? ? ? ? ? ? ? ? 75 57 E8 ? ? ? ? 84 C0");
        auto patchAddressDLSSGCheck3 = (void*) scanner::GetAddress(exeModule, patternDLSSGCheck3, 0);

        if (patchAddressDLSSGCheck3 != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddressDLSSGCheck3, &patch);
        }

        _patchResult = patchAddressDLSSGCheck1 != nullptr;
        return;
    }

    // DLSSG
    // inline patch
    //
    // Project Borealis: Prologue, Atomic Heart, ARK: Survival Ascended, Little Nightmares III, Stellar Blade
    if (CHECK_UE(projectborealis) || CHECK_UE(atomicheart) || exeName == "arkascended.exe" ||
        exeName == "littlenightmaresiii.exe" || CHECK_UE(sb))
    {
        std::string_view pattern("80 3D ? ? ? ? ? 74 0D 80 3D ? ? ? ? ? 0F 84 ? ? ? ? 80 3D ? ? ? ? ? 0F 85 ? ? ? ? 81 "
                                 "3D ? ? ? ? ? ? ? ? 74");
        uintptr_t start = 0;
        void* patchAddress = nullptr;
        do
        {
            patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 35, start);
            if (patchAddress != nullptr)
            {
                std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
                patcher::PatchAddress(patchAddress, &patch);
                start = (uintptr_t) patchAddress + 46;
            }
        } while (patchAddress != nullptr);
        return;
    }

    // DLSSG, Redfall
    // inline patch
    if (exeName == "redfall.exe")
    {
        std::string_view pattern2("80 3D ? ? ? ? ? 74 0D 80 3D ? ? ? ? ? 0F 84 ? ? ? ? 80 3D ? ? ? ? ? 0F 85 ? ? ? ? "
                                  "81 3D ? ? ? ? ? ? ? ? 0F 85");
        auto patchAddress2 = (void*) scanner::GetAddress(exeModule, pattern2, 35);

        if (patchAddress2 != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress2, &patch);
        }
        return;
    }

    // DLSSG, The Outer Worlds 2
    // inline patch
    if (CHECK_UE(theouterworlds2))
    {
        std::string_view pattern(
            "44 38 ? ? ? ? ? 0F 85 ? ? ? ? 44 38 ? ? ? ? ? 0F 85 ? ? ? ? 81 3D ? ? ? ? ? ? ? ? 0F 85");
        uintptr_t start = 0;
        void* patchAddress = nullptr;
        do
        {
            patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 26, start);
            if (patchAddress != nullptr)
            {
                std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
                patcher::PatchAddress(patchAddress, &patch);
                start = (uintptr_t) patchAddress + 38;
            }
        } while (patchAddress != nullptr);
        return;
    }

    // DLSSG, FINAL FANTASY VII REBIRTH
    // inline patch
    if (exeName == "ff7rebirth_.exe")
    {
        std::string_view pattern2("48 85 C9 0F 84 ? ? ? ? 81 3D ? ? ? ? ? ? ? ? 0F 85");
        auto patchAddress2 = (void*) scanner::GetAddress(exeModule, pattern2, 9);

        if (patchAddress2 != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress2, &patch);
        }
        return;
    }

    // DLSSG, Directive 8020
    // inline patch
    if (CHECK_UE(directive8020))
    {
        std::string_view pattern("80 3D ? ? ? ? ? 74 0D 80 3D ? ? ? ? ? 0F 84 ? ? ? ? 80 3D ? ? ? ? ? 0F 85 ? ? ? ? 81 "
                                 "3D ? ? ? ? ? ? ? ? 74");
        uintptr_t start = 0;
        void* patchAddress = nullptr;
        do
        {
            patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 35, start);
            if (patchAddress != nullptr)
            {
                std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
                patcher::PatchAddress(patchAddress, &patch);
                start = (uintptr_t) patchAddress + 46;
            }
        } while (patchAddress != nullptr);
        return;
    }

    // LEGO Batman: Legacy of the Dark Knight
    // inline patch
    if (CHECK_UE(legobatmanlotdk))
    {
        std::string_view pattern("0F 85 ? ? ? ? 81 3D ? ? ? ? ? ? ? ? 0F 85");
        uintptr_t start = 0;
        void* patchAddress = nullptr;
        do
        {
            patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 6, start);
            if (patchAddress != nullptr)
            {
                std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
                patcher::PatchAddress(patchAddress, &patch);
                start = (uintptr_t) patchAddress;
            }
        } while (patchAddress != nullptr);
        return;
    }

    // DLSSG, Gears of War: E-Day
    // inline patch
    if (exeName == "goweday-steam.exe")
    {
        // SL checks
        std::string_view pattern("75 1C 81 3D ? ? ? ? ? ? ? ? 74");
        uintptr_t start = 0;
        void* patchAddress = nullptr;
        do
        {
            patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 2, start);
            if (patchAddress != nullptr)
            {
                std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
                patcher::PatchAddress(patchAddress, &patch);
                start = (uintptr_t) patchAddress;
            }
        } while (patchAddress != nullptr);

        // IsNvidia check above 2nd L"FFXFrameInterpolation"
        std::string_view pattern3("89 3C 8A EB 72 81 3D ? ? ? ? ? ? ? ? 75");
        auto patchAddress3 = (void*) scanner::GetAddress(exeModule, pattern3, 5);

        if (patchAddress3 != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress3, &patch);
        }

        // Some IsNvidia check (redundant?)
        std::string_view pattern2("44 38 ? ? ? ? ? 0F 85 ? ? ? ? 81 3D ? ? ? ? ? ? ? ? 74");
        auto patchAddress2 = (void*) scanner::GetAddress(exeModule, pattern2, 13);

        if (patchAddress2 != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress2, &patch);
        }

        // New SL config check
        std::string_view pattern4("4C 8B E9 75 10 81 3D ? ? ? ? ? ? ? ? 0F");
        auto patchAddress4 = (void*) scanner::GetAddress(exeModule, pattern4, 5);

        if (patchAddress4 != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress4, &patch);
        }
        return;
    }

    // DLSSG, Gears of War: E-Day (Xbox / Game Pass)
    // inline patch
    if (exeName == "goweday.exe")
    {
        // SL checks
        std::string_view pattern("75 1C 81 3D ? ? ? ? DE 10 00 00 74");
        uintptr_t start = 0;
        void* patchAddress = nullptr;
        do
        {
            patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 2, start);
            if (patchAddress != nullptr)
            {
                std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
                patcher::PatchAddress(patchAddress, &patch);
                start = (uintptr_t) patchAddress;
            }
        } while (patchAddress != nullptr);

        // IsNvidia check above 2nd L"FFXFrameInterpolation"
        std::string_view pattern3("E8 ? ? ? ? EB ? 81 3D ? ? ? ? DE 10 00 00 75");
        auto patchAddress3 = (void*) scanner::GetAddress(exeModule, pattern3, 7);

        if (patchAddress3 != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress3, &patch);
        }

        // Some IsNvidia check (redundant?)
        std::string_view pattern2("44 38 ? ? ? ? ? 0F 85 ? ? ? ? 81 3D ? ? ? ? ? ? ? ? 74");
        auto patchAddress2 = (void*) scanner::GetAddress(exeModule, pattern2, 13);

        if (patchAddress2 != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress2, &patch);
        }

        // New SL config check
        std::string_view pattern4("4C 8B ? 75 10 81 3D ? ? ? ? ? ? ? ? 0F");
        auto patchAddress4 = (void*) scanner::GetAddress(exeModule, pattern4, 5);

        if (patchAddress4 != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress4, &patch);
        }
        return;
    }

    // DLSSG, STAR WARS Jedi: Survivor
    if (exeName == "jedisurvivor.exe")
    {
        std::string_view pattern2(
            "80 3D ? ? ? ? ? 74 09 80 3D ? ? ? ? ? 74 2D 80 3D ? ? ? ? ? 75 24 E8 ? ? ? ? 84 C0 74");
        auto patchAddress2 = (void*) scanner::GetAddress(exeModule, pattern2, 32);

        if (patchAddress2 != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress2, &patch);
        }
        return;
    }

    // DLSSG, Icarus
    if (CHECK_UE(icarus))
    {
        std::string_view pattern2(
            "80 3D ? ? ? ? ? 74 09 80 3D ? ? ? ? ? 74 24 80 3D ? ? ? ? ? 75 1B E8 ? ? ? ? 84 C0 74");
        auto patchAddress2 = (void*) scanner::GetAddress(exeModule, pattern2, 32);

        if (patchAddress2 != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress2, &patch);
        }
        return;
    }

    // DLSSG, Bellwright
    if (CHECK_UE(bellwrightgame))
    {
        std::string_view pattern("75 ? C7 05 ? ? ? ? 02 00 00 00 B8 02 00 00 00");
        uintptr_t start = 0;
        void* patchAddress = nullptr;
        bool patched = false;
        do
        {
            patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 0, start);
            if (patchAddress != nullptr)
            {
                std::vector<BYTE> patch = { 0xEB };
                patcher::PatchAddress(patchAddress, &patch);
                start = (uintptr_t) patchAddress;
                patched = true;
            }
        } while (patchAddress != nullptr);

        // DLSSG string menu check
        std::string_view pattern2(
            "8B 02 83 F8 01 0F 84 ? ? ? ? 83 F8 02 75 0F 48 8B 09 48 8B 89 E0 03 00 00 E9 ? ? ? ? B0 01 C3");
        auto patchAddress2 = (void*) scanner::GetAddress(exeModule, pattern2, 0);

        if (patchAddress2 != nullptr)
        {
            std::vector<BYTE> patch = { 0xB0, 0x01, 0xC3 };
            patcher::PatchAddress(patchAddress2, &patch);
        }

        _patchResult = patched || patchAddress2 != nullptr;
        return;
    }

    // DLSSG, METAL GEAR SOLID Δ: SNAKE EATER
    if (CHECK_UE(mgsdelta))
    {
        // Make slForceTagging always return true
        std::string_view pattern2("48 83 EC 28 65 48 8B 04 25 58 00 00 00 B9 E4 00 00 00 48 8B 00 8B 04 01 39 ? ? ? ? "
                                  "? 7F 1E 80 3D ? ? ? ? ? 75");
        auto patchAddress2 = (void*) scanner::GetAddress(exeModule, pattern2, 0);

        if (patchAddress2 != nullptr)
        {
            std::vector<BYTE> patch = { 0xB0, 0x01, 0xC3 };
            patcher::PatchAddress(patchAddress2, &patch);
        }

        //// DLSSG
        // std::string_view patternDLSSGCheck1("80 3D ? ? ? ? ? 74 0D 80 3D ? ? ? ? ? 0F 84 ? ? ? ? 80 3D ? ? ? ? ? 0F
        // 85 "
        //                                     "? ? ? ? 81 3D ? ? ? ? ? ? ? ? 74 19 B9 02 00 00 00 C6 05");
        // auto patchAddressDLSSGCheck1 = (void*) scanner::GetAddress(exeModule, patternDLSSGCheck1, 35);

        // if (patchAddressDLSSGCheck1 != nullptr)
        //{
        //     std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
        //     patcher::PatchAddress(patchAddressDLSSGCheck1, &patch);
        // }
        return;
    }

    // DLSSG, S.T.A.L.K.E.R. 2: Heart of Chornobyl
    // inline patch
    // Both DLSS and SL checks are xrefs to the general isNvidia CMP
    if (CHECK_UE(stalker2))
    {
        std::string_view pattern("E8 ? ? ? ? 84 C0 0F 84 ? ? ? ? 80 3D ? ? ? ? ? 0F 85 ? ? ? ? F6 05");
        uintptr_t start = 0;
        void* patchAddress = nullptr;
        do
        {
            patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 7, start);
            if (patchAddress != nullptr)
            {
                std::vector<BYTE> patch = { 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
                patcher::PatchAddress(patchAddress, &patch);
                start = (uintptr_t) patchAddress;
            }
        } while (patchAddress != nullptr);
        return;
    }

    // Halo: Campaign Evolved
    // inline patch
    if (exeName == "halocampaignevolved.exe")
    {
        std::string_view pattern("80 3D ? ? ? ? ? 74 0D 80 3D ? ? ? ? ? 0F 84 ? ? ? ? 80 3D ? ? ? ? ? 0F 85 ? ? ? ? 81 "
                                 "3D ? ? ? ? ? ? ? ? 74");
        uintptr_t start = 0;
        void* patchAddress = nullptr;
        do
        {
            patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 35, start);
            if (patchAddress != nullptr)
            {
                std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
                patcher::PatchAddress(patchAddress, &patch);
                start = (uintptr_t) patchAddress + 46;
            }
        } while (patchAddress != nullptr);
        return;
    }

    // DLSSG, Clair Obscur: Expedition 33 (+ GOG)
    if (CHECK_UE(sandfall) || CHECK_UE(sandfallgog))
    {
        // DLSSG Streamline checks
        std::string_view pattern("75 ? C7 05 ? ? ? ? 02 00 00 00 B8 02 00 00 00");
        uintptr_t start = 0;
        void* patchAddress = nullptr;
        do
        {
            patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 0, start);
            if (patchAddress != nullptr)
            {
                std::vector<BYTE> patch = { 0xEB };
                patcher::PatchAddress(patchAddress, &patch);
                start = (uintptr_t) patchAddress;
            }
        } while (patchAddress != nullptr);

        // DLSSG menu string check
        std::string_view pattern2("8B D8 45 33 FF E8 ? ? ? ? 84 C0 0F 84");
        auto patchAddress2 = (void*) scanner::GetAddress(exeModule, pattern2, 10);

        if (patchAddress2 != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress2, &patch);
        }
        return;
    }

    // DLSSG, Avowed
    if (CHECK_UE(avowed))
    {
        std::string_view pattern("75 ? C7 05 ? ? ? ? 02 00 00 00 B8 02 00 00 00");
        uintptr_t start = 0;
        void* patchAddress = nullptr;
        do
        {
            patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 0, start);
            if (patchAddress != nullptr)
            {
                std::vector<BYTE> patch = { 0xEB };
                patcher::PatchAddress(patchAddress, &patch);
                start = (uintptr_t) patchAddress;
            }
        } while (patchAddress != nullptr);

        // For 2.0 update - inline patch
        if (patchAddress == nullptr)
        {
            std::string_view pattern2("80 3D ? ? ? ? ? 0F 85 ? ? ? ? B8 02 00 00 00 81 3D ? ? ? ? ? ? ? ? 0F 85");
            uintptr_t start = 0;
            void* patchAddress2 = nullptr;
            do
            {
                patchAddress2 = (void*) scanner::GetAddress(exeModule, pattern2, 18, start);
                if (patchAddress2 != nullptr)
                {
                    std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
                    patcher::PatchAddress(patchAddress2, &patch);
                    start = (uintptr_t) patchAddress2 + 30;
                }
            } while (patchAddress2 != nullptr);
        }
        return;
    }

    // DLSSG, Mortal Shell II
    if (CHECK_UE(mortalshell2))
    {
        {
            std::string_view pattern("E8 ? ? ? ? 84 C0 75 ? C7 05");
            uintptr_t start = 0;
            void* patchAddress = nullptr;
            do
            {
                patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 7, start);
                if (patchAddress != nullptr)
                {
                    std::vector<BYTE> patch = { 0xEB };
                    patcher::PatchAddress(patchAddress, &patch);
                    start = (uintptr_t) patchAddress;
                }
            } while (patchAddress != nullptr);

            // This game apparently has a check inside a script
            // We can't patch the script itself BUT it calls a special function inside the exe to grab the GPU's name
            // We replace the address of the global adapater name with a pointer to our "Nvidia"
            std::string_view pattern2("48 63 3D ? ? ? ? 48 8B 35 ? ? ? ? 48 89 4C 24");
            auto patchAddress2 = (void*) scanner::GetAddress(exeModule, pattern2, 0);
            if (patchAddress2 != nullptr)
            {
                std::vector<BYTE> patch = {
                    0x6A, 0x07,                                     // push 7 (Length of Nvidia + null terminator)
                    0x5F,                                           // pop rdi
                    0x48, 0xBE,                                     // mov rsi, ...
                    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, // To be filled with a pointer to the string
                    0x90                                            // nop
                };

                static const wchar_t* nvidiaString = L"Nvidia";
                memcpy(&patch[5], &nvidiaString, sizeof(void*));

                patcher::PatchAddress(patchAddress2, &patch);
            }
        }
        return;
    }

    // DLSSG, Beast of Reincarnation
    // SL plugin added with Update 1.0.9
    if (CHECK_UE(beastofreincarnation))
    {
        std::string_view pattern(
            "80 3D ? ? ? ? ? 74 0D 80 3D ? ? ? ? ? 0F 84 ? ? ? ? 80 3D ? ? ? ? ? 0F 85 ? ? ? ? E8 ? ? ? ? 84 C0 75");
        uintptr_t start = 0;
        void* patchAddress = nullptr;
        do
        {
            patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 40, start);
            if (patchAddress != nullptr)
            {
                std::vector<BYTE> patch = { 0x0C, 0x01 };
                patcher::PatchAddress(patchAddress, &patch);
                start = (uintptr_t) patchAddress;
            }
        } while (patchAddress != nullptr);
        return;
    }

    // DLSSG, The Blood of Dawnwalker (+ WinGDK)
    // inline patch
    if (exeName == "dawnwalker.exe" || CHECK_UE(dawnwalker))
    {
        std::string_view pattern(
            "44 38 ? ? ? ? ? 0F 85 ? ? ? ? 44 38 ? ? ? ? ? 0F 85 ? ? ? ? 81 3D ? ? ? ? ? ? ? ? 0F");
        uintptr_t start = 0;
        void* patchAddress = nullptr;
        do
        {
            patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 26, start);
            if (patchAddress != nullptr)
            {
                std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
                patcher::PatchAddress(patchAddress, &patch);
                start = (uintptr_t) patchAddress;
            }
        } while (patchAddress != nullptr);
        return;
    }

    // DLSSG, Valor Mortis
    if (CHECK_UE(valormortis))
    {
        std::string_view pattern("75 ? C7 05 ? ? ? ? 02 00 00 00 B8 02 00 00 00");
        uintptr_t start = 0;
        void* patchAddress = nullptr;
        do
        {
            patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 0, start);
            if (patchAddress != nullptr)
            {
                std::vector<BYTE> patch = { 0xEB };
                patcher::PatchAddress(patchAddress, &patch);
                start = (uintptr_t) patchAddress;
            }
        } while (patchAddress != nullptr);

        // Another SL check
        std::string_view pattern2("75 29 E8 ? ? ? ? 84 C0 75");
        auto patchAddress2 = (void*) scanner::GetAddress(exeModule, pattern2, 7);

        if (patchAddress2 != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress2, &patch);
        }

        // Reflex Markers check?
        std::string_view pattern3("48 83 EC ? E8 ? ? ? ? 81 3D ? ? ? ? ? ? ? ? ?");
        auto patchAddress3 = (void*) scanner::GetAddress(exeModule, pattern3, 9);

        if (patchAddress3 != nullptr)
        {
            std::vector<BYTE> patch = { 0x39, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress3, &patch);
        }
        return;
    }

    // DLSSG, Rivage
    if (CHECK_UE(rivage))
    {
        std::string_view pattern("75 ? C7 05 ? ? ? ? 02 00 00 00 B8 02 00 00 00");
        uintptr_t start = 0;
        void* patchAddress = nullptr;
        do
        {
            patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 0, start);
            if (patchAddress != nullptr)
            {
                std::vector<BYTE> patch = { 0xEB };
                patcher::PatchAddress(patchAddress, &patch);
                start = (uintptr_t) patchAddress;
            }
        } while (patchAddress != nullptr);

        // Another SL check
        std::string_view pattern2("75 29 E8 ? ? ? ? 84 C0 75");
        auto patchAddress2 = (void*) scanner::GetAddress(exeModule, pattern2, 7);

        if (patchAddress2 != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress2, &patch);
        }
        return;
    }

    // DLSSG, Borderlands 4
    // SL checks are CALLs/xrefs to the 2nd isNvidia CMP below the DLSS CMP check
    if (exeName == "borderlands4.exe")
    {
        std::string_view pattern("0F 85 ? ? ? ? E8 ? ? ? ? 84 C0 0F 84 ? ? ? ? B8");
        uintptr_t start = 0;
        void* patchAddress = nullptr;
        do
        {
            patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 11, start);
            if (patchAddress != nullptr)
            {
                std::vector<BYTE> patch = { 0x0C, 0x01 };
                patcher::PatchAddress(patchAddress, &patch);
                start = (uintptr_t) patchAddress;
            }
        } while (patchAddress != nullptr);

        // The D3D12 viewport only picks a swapchain provider that passes two extra vendor checks.
        // FStreamlineD3D12DXGISwapchainProvider gates both on isNvidia, so without these the
        // FSR3 swapchain is used and sl.dlss_g never gets to present.

        // First check is a bare JMP to isNvidia, rel32 is needed to keep the pattern unique
        std::string_view pattern2("E9 CF F2 39 FE CC 56 48 83 EC 20 48 89 CE 85 D2 74 08 48 89 F1");
        auto patchAddress2 = (void*) scanner::GetAddress(exeModule, pattern2, 0);

        if (patchAddress2 != nullptr)
        {
            // mov al, 1; ret
            std::vector<BYTE> patch = { 0xB0, 0x01, 0xC3, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress2, &patch);
        }

        // Second check, still requires SL to be initialised
        std::string_view pattern3("48 89 CE E8 ? ? ? ? 84 C0 74 0E 48 8B 4E 08");
        auto patchAddress3 = (void*) scanner::GetAddress(exeModule, pattern3, 8);

        if (patchAddress3 != nullptr)
        {
            std::vector<BYTE> patch = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress3, &patch);
        }
        return;
    }

    // DLSSG, Hogwarts Legacy
    if (exeName == "hogwartslegacy.exe")
    {
        // SL checks
        std::string_view pattern("75 ? C7 05 ? ? ? ? 02 00 00 00 B8 02 00 00 00");
        uintptr_t start = 0;
        void* patchAddress = nullptr;
        do
        {
            patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 0, start);
            if (patchAddress != nullptr)
            {
                std::vector<BYTE> patch = { 0xEB };
                patcher::PatchAddress(patchAddress, &patch);
                start = (uintptr_t) patchAddress;
            }
        } while (patchAddress != nullptr);

        // SL init plugin
        std::string_view pattern2("E8 ? ? ? ? 84 C0 75 49 E8");
        auto patchAddress2 = (void*) scanner::GetAddress(exeModule, pattern2, 5);
        if (patchAddress2 != nullptr)
        {
            std::vector<BYTE> patch2 = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress2, &patch2);
        }

        // Another SL string - DeepDVC
        std::string_view pattern3("75 29 E8 ? ? ? ? 84 C0 75 17 B8");
        auto patchAddress3 = (void*) scanner::GetAddress(exeModule, pattern3, 7);
        if (patchAddress3 != nullptr)
        {
            std::vector<BYTE> patch3 = { 0x0C, 0x01 };
            patcher::PatchAddress(patchAddress3, &patch3);
        }
        return;
    }

    // DLSSG, Mafia: The Old Country
    if (exeName == "mafiatheoldcountry.exe")
    {
        std::string_view pattern("80 3D ? ? ? ? ? 0F 94 C0 80 3D ? ? ? ? ? 0F 95 C1 08 C1 BE 01 00 00 00 80 F9 01 0F "
                                 "85 ? ? ? ? 80 3D ? ? ? ? ? 0F 85 ? ? ? ? E8 ? ? ? ? 84 C0 0F 84");
        uintptr_t start = 0;
        void* patchAddress = nullptr;
        do
        {
            patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 54, start);
            if (patchAddress != nullptr)
            {
                std::vector<BYTE> patch = { 0x0C, 0x01 };
                patcher::PatchAddress(patchAddress, &patch);
                start = (uintptr_t) patchAddress + 54;
            }
        } while (patchAddress != nullptr);
        return;
    }

    // DLSSG, Sackboy
    if (CHECK_UE(sackboy))
    {
        // DLSSG Streamline checks
        std::string_view pattern("0F 84 ? ? ? ? 48 8B 5D ? 45 33 F6");
        uintptr_t start = 0;
        void* patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 0, start);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = {
                0x90, 0x90, 0x90, 0x90, 0x90, 0x90,
            };
            patcher::PatchAddress(patchAddress, &patch);
        }

        std::string_view pattern2("E8 ? ? ? ? 84 C0 0F 84 ? ? ? ? 41 80 7F ? ? 0F 85");
        start = 0;
        patchAddress = (void*) scanner::GetAddress(exeModule, pattern2, 0, start);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = {
                0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90,
                0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90,
            };
            patcher::PatchAddress(patchAddress, &patch);
        }

        std::string_view pattern3("E8 ? ? ? ? 84 C0 0F 84 ? ? ? ? 40 38 6E ? 0F 85");
        start = 0;
        patchAddress = (void*) scanner::GetAddress(exeModule, pattern3, 0, start);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = {
                0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90,
                0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90,
            };
            patcher::PatchAddress(patchAddress, &patch);
        }

        std::string_view pattern4("48 83 EC ? 65 48 8B 04 25 ? ? ? ? 8B 0D ? ? ? ? BA ? ? ? ? 48 8B 0C C8 8B 04 0A 39 "
                                  "05 ? ? ? ? 7F ? 80 3D ? ? ? ? ? 74 ? 80 3D ? ? ? ? ? 74 ? 80 3D ? ? ? ? ? 75 ? E8");
        start = 0;
        patchAddress = nullptr;
        do
        {
            patchAddress = (void*) scanner::GetAddress(exeModule, pattern4, 0, start);
            if (patchAddress != nullptr)
            {
                std::vector<BYTE> patch = { 0xB0, 0x01, 0xC3 }; // return true
                patcher::PatchAddress(patchAddress, &patch);
                start = (uintptr_t) patchAddress;
            }
        } while (patchAddress != nullptr);

        std::string_view pattern5("0F 84 ? ? ? ? 33 D2 66 C7 44 24 ? ? ? 41 B8 ? ? ? ? 48 8D 4C 24 ? E8");
        start = 0;
        patchAddress = nullptr;
        do
        {
            patchAddress = (void*) scanner::GetAddress(exeModule, pattern5, 0, start);
            if (patchAddress != nullptr)
            {
                std::vector<BYTE> patch = {
                    0x90, 0x90, 0x90, 0x90, 0x90, 0x90,
                };
                patcher::PatchAddress(patchAddress, &patch);
                start = (uintptr_t) patchAddress;
            }
        } while (patchAddress != nullptr);

        std::string_view pattern7("81 BC 24 ? ? ? ? DE 10 00 00 48 8B 4C 24 ? 74");
        start = 0;
        patchAddress = (void*) scanner::GetAddress(exeModule, pattern7, 16, start);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0xEB };
            patcher::PatchAddress(patchAddress, &patch);
        }

        // D3D12 RHI creates the device via agsDriverExtensionsDX12_CreateDevice on AMD which bypasses sl.interposer
        // skip the AMD check to use the regular D3D12CreateDevice path
        std::string_view pattern8("E8 ? ? ? ? 4C 8D 35 ? ? ? ? 84 C0 0F 84 ? ? ? ? 48 8B 47 ? 4C 39 60");
        start = 0;
        patchAddress = (void*) scanner::GetAddress(exeModule, pattern8, 0, start);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x30, 0xC0, 0x90, 0x90, 0x90 }; // xor al, al
            patcher::PatchAddress(patchAddress, &patch);
        }

        std::string_view pattern6("0F 84 ? ? ? ? E8 ? ? ? ? 84 C0 0F 84 ? ? ? ? E8");
        start = 0;
        patchAddress = (void*) scanner::GetAddress(exeModule, pattern6, 0, start);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = {
                0x90, 0x90, 0x90, 0x90, 0x90, 0x90,
            };
            patcher::PatchAddress(patchAddress, &patch);
            _patchResult = true;
        }
        return;
    }

    // Streamline, No Man's Sky
    if (exeName == "nms.exe")
    {
        // slShutdown on vendor string name comparison
        std::string_view pattern("48 85 C0 0F 84 ? ? ? ? 48 8D 1D ? ? ? ? 48 8B CB");
        uintptr_t start = 0;
        void* patchAddress = (void*) scanner::GetAddress(exeModule, pattern, 0, start);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = {
                0xEB,
                0x6E,
            };
            patcher::PatchAddress(patchAddress, &patch);
        }

        // sl dispatch check, var set by a vendorid != amd
        // check controls call to a function that calls slIsFeatureSupported(1000)
        std::string_view pattern2("80 3D ? ? ? ? ? 74 ? E8 ? ? ? ? 0F B6 05");
        start = 0;
        patchAddress = (void*) scanner::GetAddress(exeModule, pattern2, 0, start);

        if (patchAddress != nullptr)
        {
            std::vector<BYTE> patch = { 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
            patcher::PatchAddress(patchAddress, &patch);

            _patchResult = true;
        }
        return;
    }
}

static void CheckForPatch()
{
    auto exeName = Util::ExePath().filename().string();
    std::transform(exeName.begin(), exeName.end(), exeName.begin(), ::tolower);
    auto exeModule = GetModuleHandle(nullptr);

    CheckForDLSSPatch(exeName, exeModule);
    CheckForDLSSGPatch(exeName, exeModule);
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved)
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
        DisableThreadLibraryCalls(hModule);
        CheckForPatch();
        break;

    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }

    return TRUE;
}
