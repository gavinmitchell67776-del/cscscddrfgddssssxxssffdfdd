#pragma once
#include <unordered_map>
#include <string>
// Add more from CSGOSkin's database / itemschema. Trimmed for brevity.
inline const std::unordered_map<int, std::string> kPaintKits = {
    {0,   "Vanilla"},     {38,  "Fade"},          {44,  "Asiimov"},
    {309, "Fade"},        {344, "Dragon Lore"},   {417, "Doppler Sapphire"},
    {652, "Hyper Beast"}, {941, "Wildfire"},      {1034,"Kill Confirmed"},
    // ... fill out as you wish
};