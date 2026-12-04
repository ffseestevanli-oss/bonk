--[[-------------------------------------------------------------------------
	STHC Bonk Link (client)

	Takes the live pieces the server sends (sh_bonklink.lua), adds them and
	redraws every placed copy. The person making the piece (single player, or
	the listen server's host) also gets the "back to Bonk" key: F8 by default,
	in Settings > Keybinds > Bonk.
---------------------------------------------------------------------------]]

local BL = STHC.BonkLink

-- Pieces with grid = 64 (Bonk's "Line up with the lot grid"): their own
-- origin goes on the game's grid. The same lines are in every file Bonk
-- exports; whichever loads first installs them.
local LV = STHC.Living
if LV then
if CLIENT and not LV.BonkGrid then
	LV.BonkGrid = 1
	local function place( kind )
		return function( p, yaw, free )
			if free then return p.x, p.y end
			local it = LV.Items[ kind ]
			local s = it and it.grid or 64
			local mn, mx = LV.Bounds( kind )
			local c = Vector( ( mn.x + mx.x ) / 2, ( mn.y + mx.y ) / 2, 0 )
			c:Rotate( Angle( 0, math.Round( ( yaw or 0 ) / 90 ) * 90, 0 ) )
			return math.Round( ( p.x - c.x ) / s ) * s, math.Round( ( p.y - c.y ) / s ) * s
		end
	end
	function LV.BonkGridApply()
		local F = STHC.Furnish
		if not ( F and F.Builtins ) then return end
		for _, def in pairs( F.Builtins ) do
			local it = def.living and LV.Items[ def.kind ]
			if it and it.grid then def.Place = place( def.kind ) end
		end
	end
	local base = LV.SetupClient
	if base then function LV.SetupClient( ... ) base( ... ) LV.BonkGridApply() end end
	hook.Add( "STHC_ModulesLoaded", "Bonk_GridPlace", function() timer.Simple( 0, LV.BonkGridApply ) end )
	timer.Simple( 0, LV.BonkGridApply )
end
end
local NET_PIECE, NET_HELLO = "sthc_bonklink_piece", "sthc_bonklink_hello"
local partsIn = {}   -- [ id ] = { rev, count, got = { [ c ] = data } }

local function hello()
	net.Start( NET_HELLO )
	net.SendToServer()
end
hook.Add( "InitPostEntity", "STHC_BonkLink", function() timer.Simple( 1, hello ) end )
-- loaded once the game is already up (a Lua refresh): ask again
if IsValid( LocalPlayer() ) then timer.Simple( 0, hello ) end

-- Says in the console which of a live piece's materials the game can't
-- draw (the purple checker) and why: no VMT, or no texture behind it
local warned = {}
function BL.CheckMaterials( id, def )
	for key, m in pairs( def.materials or {} ) do
		local vmt = m.vmt
		local mat = Material( vmt )
		if mat:IsError() or ( mat:GetTexture( "$basetexture" ) and mat:GetTexture( "$basetexture" ):IsError() ) then
			local why
			if not file.Exists( "materials/" .. vmt .. ".vmt", "GAME" ) then
				why = "materials/" .. vmt .. ".vmt isn't there"
			else
				local tex = mat:GetString( "$basetexture" ) or "?"
				why = file.Exists( "materials/" .. tex .. ".vtf", "GAME" ) and ( "materials/" .. tex .. ".vtf won't load (not a VTF the game reads?)" )
					or ( "its texture materials/" .. tex .. ".vtf isn't there" )
			end
			local wk = id .. key .. vmt
			if not warned[ wk ] then
				warned[ wk ] = true
				MsgC( Color( 242, 120, 75 ), "[Bonk Link] ", color_white, id .. ": material " .. key .. " can't be drawn: " .. why .. "\n" )
			end
		end
	end
end

net.Receive( NET_PIECE, function()
	local id = net.ReadString()
	local rev, kind = net.ReadUInt( 32 ), net.ReadUInt( 16 )
	local c, count = net.ReadUInt( 16 ), net.ReadUInt( 16 )
	local len = net.ReadUInt( 32 )
	local data = net.ReadData( len )
	local p = partsIn[ id ]
	if not p or p.rev ~= rev then p = { rev = rev, count = count, got = {}, n = 0 } partsIn[ id ] = p end
	if not p.got[ c ] then p.got[ c ] = data p.n = p.n + 1 end
	if p.n < p.count then return end
	partsIn[ id ] = nil
	local buf = {}
	for i = 1, p.count do buf[ i ] = p.got[ i ] end
	local text = util.Decompress( table.concat( buf ) )
	local def, why = BL.ParseTable( text )
	local it
	if def then it, why = BL.Apply( def ) end
	if not it then
		MsgC( Color( 242, 120, 75 ), "[Bonk Link] ", color_white, id .. " skipped: " .. tostring( why ) .. "\n" )
		return
	end
	if kind ~= 0 and it.kind ~= kind then
		MsgC( Color( 242, 120, 75 ), "[Bonk Link] ", color_white, id .. " has kind " .. it.kind .. " here but " .. kind .. " on the server: rejoin to fix\n" )
	end
	BL.Live[ id ] = { text = text, rev = rev, kind = it.kind }
	BL.CheckMaterials( id, def )
	-- every placed copy draws the new shape (and the room batches redo their furniture)
	local cmds = concommand.GetTable()
	if cmds.sthc_living_rebuild_meshes then RunConsoleCommand( "sthc_living_rebuild_meshes" ) end
	-- only the lots it stands on redo their batches
	local B = STHC.LOD and STHC.LOD.Batch
	if B and B.MarkDirty then
		local lots = {}
		for _, e in ipairs( ents.FindByClass( "sthc_living" ) ) do
			if e.GetKind and e:GetKind() == it.kind then
				local lot = e:GetNW2Int( "sthc_furn_lot", 0 )
				if lot > 0 and not lots[ lot ] then lots[ lot ] = true B.MarkDirty( lot ) end
			end
		end
	elseif cmds.sthc_batch_rebuild then
		RunConsoleCommand( "sthc_batch_rebuild" )
	end
	BL.LastUpdate = { id = id, name = it.name or id, at = RealTime() }
end )

-------------------------------------------------------------------------
-- Back to Bonk: the person making the piece only
-------------------------------------------------------------------------
local function isMaker()
	if game.SinglePlayer() then return true end
	local lp = LocalPlayer()
	return IsValid( lp ) and lp:IsListenServerHost() and BL.Enabled()
end

local function linked()
	return isMaker() and file.Exists( BL.DIR .. "stamp.txt", "DATA" )
end

local K = STHC.Keys
if K and K.Register then
	local has = false
	for _, g in ipairs( K.GROUPS ) do if g == "Bonk" then has = true end end
	if not has then K.GROUPS[ #K.GROUPS + 1 ] = "Bonk" end
	K.Register( "bonk_switch", { group = "Bonk", name = "Back to Bonk", keys = { KEY_F8 }, order = 1,
		desc = "While Bonk! is linked: bring Bonk's window forward to keep modelling" } )
end

local function bindDown( b )
	if not b then return false end
	local key = istable( b ) and b[ 1 ] or b
	if not isnumber( key ) or not input.IsKeyDown( key ) then return false end
	if istable( b ) then
		local shift = input.IsKeyDown( KEY_LSHIFT ) or input.IsKeyDown( KEY_RSHIFT )
		local ctrl = input.IsKeyDown( KEY_LCONTROL ) or input.IsKeyDown( KEY_RCONTROL )
		local alt = input.IsKeyDown( KEY_LALT ) or input.IsKeyDown( KEY_RALT )
		if ( b.shift or false ) ~= shift or ( b.ctrl or false ) ~= ctrl or ( b.alt or false ) ~= alt then return false end
	end
	return true
end

function BL.BackToBonk()
	if not linked() then return end
	local n = tonumber( file.Read( BL.DIR .. "to_bonk.txt", "DATA" ) or "0" ) or 0
	file.Write( BL.DIR .. "to_bonk.txt", tostring( n + 1 ) )
	BL.SentAt = RealTime()
end
concommand.Add( "sthc_bonk", function() BL.BackToBonk() end, nil, "Bring Bonk! forward (Bonk Link)" )

local wasDown = false
hook.Add( "Think", "STHC_BonkLinkKey", function()
	local binds = K and K.Get and K.Get( "bonk_switch" ) or { KEY_F8 }
	local down = bindDown( binds[ 1 ] ) or bindDown( binds[ 2 ] )
	if down and not wasDown then
		local focus = vgui.GetKeyboardFocus()
		local typing = IsValid( focus ) and focus.GetClassName and focus:GetClassName() == "TextEntry"
		if not typing and not gui.IsConsoleVisible() and not ( K and K.Busy and K.Busy() ) then BL.BackToBonk() end
	end
	wasDown = down
end )

-- a small note in the corner while linked
hook.Add( "HUDPaint", "STHC_BonkLink", function()
	if not linked() then return end
	local u = BL.LastUpdate
	local K2 = STHC.Keys
	local key = K2 and K2.Label and K2.Label( "bonk_switch" ) or "F8"
	local txt = "Bonk Link " .. BL.VERSION .. "  \194\183  " .. key .. ": back to Bonk"
	if u and RealTime() - u.at < 3 then txt = "Bonk Link  \194\183  " .. u.name .. " updated" end
	if BL.SentAt and RealTime() - BL.SentAt < 2 then txt = "Bonk Link  \194\183  over to Bonk..." end
	surface.SetFont( "DermaDefaultBold" )
	local w, h = surface.GetTextSize( txt )
	local x, y = ScrW() - w - 28, 16
	draw.RoundedBox( 6, x - 10, y - 5, w + 20, h + 10, Color( 28, 40, 48, 220 ) )
	draw.SimpleText( txt, "DermaDefaultBold", x, y, Color( 92, 198, 180 ) )
end )
