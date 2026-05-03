#pragma once
#include <unordered_map>
#include <string>
inline const std::unordered_map<int, std::string> kWeaponDefs = {
    {1, "Deagle"},  {3, "Five-SeveN"}, {4, "Glock-18"}, {7, "AK-47"},
    {9, "AWP"},     {16,"M4A4"},       {17,"MAC-10"},   {34,"MP9"},
    {36,"P250"},    {38,"SCAR-20"},    {60,"M4A1-S"},   {61,"USP-S"},
    {63,"CZ75-Auto"},
    {500,"Bayonet"}, {505,"Flip"}, {506,"Gut"}, {507,"Karambit"}, {508,"M9 Bayonet"},
    {5027,"Bloodhound Gloves"}, {5030,"Sport Gloves"}, {5031,"Driver Gloves"},
    {5032,"Hand Wraps"},        {5033,"Moto Gloves"},  {5034,"Specialist Gloves"},
    {5035,"Hydra Gloves"},
};