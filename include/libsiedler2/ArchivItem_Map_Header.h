// Copyright (C) 2005 - 2021 Settlers Freaks (sf-team at siedler25.org)
//
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include "ArchivItem.h"
#include <array>
#include <cstdint>
#include <iosfwd>
#include <string>

namespace libsiedler2 {
/// Connected land or water on a map. Used by the original game, e.g. for ships
struct MapArea
{
    enum class Type : uint8_t
    {
        Unused = 0,
        Land = 1,
        Water = 2
    };
    Type type = Type::Unused;
    /// First point of the area
    uint16_t x = 0, y = 0;
    /// Number of points
    uint32_t size = 0;
};

/// Klasse für einen Mapheader.
class ArchivItem_Map_Header : public ArchivItem
{
public:
    /// Maximum number of players supported in the map header
    static constexpr unsigned maxPlayers = 7; // S2 supports only 7 players

    /// Number of entries in the list of areas
    static constexpr unsigned maxAreas = 250;

    ArchivItem_Map_Header();
    ~ArchivItem_Map_Header() override;
    RTTR_CLONEABLE(ArchivItem_Map_Header)

    /// lädt den Mapheader aus einer Datei.
    int load(std::istream& file);
    /// schreibt den Mapheader in eine Datei.
    int write(std::ostream& file) const;

    uint16_t getWidth() const;
    void setWidth(uint16_t width);

    uint16_t getHeight() const;
    void setHeight(uint16_t height);

    uint8_t getGfxSet() const;
    void setGfxSet(uint8_t gfxset);

    uint8_t getNumPlayers() const;
    void setNumPlayers(uint8_t numPlayers);

    const std::string& getAuthor() const;
    void setAuthor(const std::string& author);

    void setPlayerHQ(uint32_t player, uint16_t x, uint16_t y);
    void getPlayerHQ(uint32_t player, uint16_t& x, uint16_t& y) const;

    /// Get an entry of the list of areas
    MapArea getArea(unsigned index) const;
    void setArea(unsigned index, const MapArea& area);

    /// The original editor marks maps that can't be played. Other editors may set this for valid maps too
    bool isMarkedInvalid() const { return isInvalid != 0; }
    void setMarkedInvalid(bool invalid) { isInvalid = invalid ? 1 : 0; }

    bool hasExtraWord() const { return hasExtraWord_; }

private:
    uint16_t width = 0;
    uint16_t height = 0;
    uint8_t gfxset = 0;
    uint8_t numPlayers = 0;
    std::string author_;
    std::array<uint16_t, maxPlayers> playerHQx{}, playerHQy{};
    uint8_t isInvalid = 0;
    std::array<uint8_t, maxPlayers> playerFaces{};
    /// Entries with: uint8 type, uint16 x,y, uint32 size
    static constexpr unsigned areaEntrySize = 9;
    std::array<uint8_t, maxAreas * areaEntrySize> areaInfos{};
    bool hasExtraWord_ = false;
};
} // namespace libsiedler2
