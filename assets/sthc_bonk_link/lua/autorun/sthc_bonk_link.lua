--[[-------------------------------------------------------------------------
	STHC Bonk Link: loader

	A separate companion to Steventechno's Towns & Cities, only for making
	pieces with Bonk! Model Prop-Inator! T&C Edition. It leaves STHC's own
	files alone and loads after STHC's modules (hook STHC_ModulesLoaded),
	or does nothing at all when STHC isn't installed.
---------------------------------------------------------------------------]]

local DIR = "sthc_bonk_link/"
if SERVER then
	AddCSLuaFile( DIR .. "sh_bonklink.lua" )
	AddCSLuaFile( DIR .. "cl_bonklink.lua" )
end

local loaded = false
local function load()
	if loaded or not ( STHC and STHC.Living and STHC.Living.AddCustomPiece ) then return end
	loaded = true
	include( DIR .. "sh_bonklink.lua" )
	if SERVER then include( DIR .. "sv_bonklink.lua" ) else include( DIR .. "cl_bonklink.lua" ) end
	STHC.BonkLink.FixIcons()
end

-- STHC may load before or after this file
if STHC and STHC.LoadedModules then load() end
hook.Add( "STHC_ModulesLoaded", "STHC_BonkLink_Load", function() timer.Simple( 0, load ) end )
hook.Add( "Initialize", "STHC_BonkLink_Load", load )
