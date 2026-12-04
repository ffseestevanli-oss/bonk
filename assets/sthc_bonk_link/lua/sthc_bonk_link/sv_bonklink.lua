--[[-------------------------------------------------------------------------
	STHC Bonk Link (server)

	Reads the pieces Bonk writes (data/bonk_link/), adds them, and sends them
	to every player who said hello (the host, and on a listen server anyone
	who joins, late joiners too), in the order they were added so the kinds
	match. See sh_bonklink.lua.

	Console (server): sthc_bonk_status   the live pieces, whether a click can
	                                     place them, and their copies
---------------------------------------------------------------------------]]

local BL = STHC.BonkLink
local NET_PIECE, NET_HELLO = "sthc_bonklink_piece", "sthc_bonklink_hello"
util.AddNetworkString( NET_PIECE )
util.AddNetworkString( NET_HELLO )

local CHUNK = 60000
BL.Ready = BL.Ready or {}   -- [ ply ] = true once its client asked (kept over a Lua refresh)
local ready = BL.Ready
local lastStamp, lastScan = nil, 0

local function send( id, rec, target )
	local packed = util.Compress( rec.text ) or ""
	local count = math.max( 1, math.ceil( #packed / CHUNK ) )
	for c = 1, count do
		local part = string.sub( packed, ( c - 1 ) * CHUNK + 1, c * CHUNK )
		net.Start( NET_PIECE )
		net.WriteString( id )
		net.WriteUInt( rec.rev, 32 )
		net.WriteUInt( rec.kind or 0, 16 )
		net.WriteUInt( c, 16 )
		net.WriteUInt( count, 16 )
		net.WriteUInt( #part, 32 )
		net.WriteData( part, #part )
		net.Send( target )
	end
end

local function readyPlayers()
	local t = {}
	for ply in pairs( ready ) do if IsValid( ply ) then t[ #t + 1 ] = ply else ready[ ply ] = nil end end
	return t
end

-- A piece that's new to this game: copies of it saved on a lot couldn't be
-- spawned when the lot loaded (the piece wasn't known yet), so they are now.
-- Only the records without an entity, only once per piece.
local function spawnSaved( model )
	local F, L = STHC.Furnish, STHC.Lots
	if not ( F and F.SpawnItem and F.GetData and L and L.GetAll ) then return 0 end
	local n = 0
	for _, lot in pairs( L.GetAll() ) do
		local d = F.GetData( lot, false )
		local made = false
		for key, r in pairs( d and d.items or {} ) do
			if istable( r ) and r.m == model then
				local e = F.Ents and F.Ents[ lot.id ] and F.Ents[ lot.id ][ key ]
				if not IsValid( e ) and IsValid( F.SpawnItem( lot, key, r ) ) then n, made = n + 1, true end
			end
		end
		if made then hook.Run( "STHC_FurnishChanged", lot ) end
	end
	return n
end

-- Every piece file: add the new and changed ones, send them on.
local function scan()
	local files = file.Find( BL.DIR .. "pieces/*.txt", "DATA" )
	table.sort( files )
	for _, f in ipairs( files ) do
		local text = file.Read( BL.DIR .. "pieces/" .. f, "DATA" )
		local id = string.match( f, "^(.+)%.txt$" )
		local rec = BL.Live[ id ]
		if text and id and not ( rec and rec.text == text ) then
			local def, why = BL.ParseTable( text )
			local it
			if def then
				if def.id ~= id then why = "its id isn't its file name" else it, why = BL.Apply( def ) end
			end
			if it then
				BL.Seq = BL.Seq + 1
				rec = { text = text, rev = ( rec and rec.rev or 0 ) + 1, order = rec and rec.order or BL.Seq, kind = it.kind }
				BL.Live[ id ] = rec
				local to = readyPlayers()
				if #to > 0 then send( id, rec, to ) end
				local back = rec.rev == 1 and spawnSaved( it.model ) or 0
				MsgC( Color( 92, 198, 180 ), "[Bonk Link] ", color_white, id .. ( rec.rev == 1 and " added" or " updated" ) .. " (kind " .. it.kind .. ")"
					.. ( back > 0 and ( ", " .. back .. " saved " .. ( back == 1 and "copy" or "copies" ) .. " put back" ) or "" ) .. "\n" )
			else
				BL.Live[ id ] = { text = text, rev = rec and rec.rev or 0, order = rec and rec.order or 0, kind = rec and rec.kind, bad = true }
				MsgC( Color( 242, 120, 75 ), "[Bonk Link] ", color_white, tostring( id ) .. " skipped: " .. tostring( why ) .. "\n" )
			end
		end
	end
end

-- What Bonk shows as the link's state
local function writeStatus()
	local t = {
		link = BL.VERSION, sthc = STHC.Version, map = game.GetMap(), time = os.time(),
		singleplayer = game.SinglePlayer(), pieces = table.Count( BL.Live ),
	}
	file.CreateDir( "bonk_link" )
	file.Write( BL.DIR .. "game.txt", util.TableToJSON( t ) )
end

timer.Create( "STHC_BonkLink", 0.3, 0, function()
	if not BL.Enabled() then return end
	-- Bonk is linked only while its stamp is there
	local stamp = file.Read( BL.DIR .. "stamp.txt", "DATA" )
	if not stamp then return end
	if stamp ~= lastStamp then
		lastStamp = stamp
		scan()
	end
	if CurTime() - lastScan > 2 then
		lastScan = CurTime()
		writeStatus()
	end
end )

-- A client is ready for pieces: everything live so far, in the order it was added
net.Receive( NET_HELLO, function( _, ply )
	if not IsValid( ply ) or not BL.Enabled() then return end
	ready[ ply ] = true
	local list = {}
	for id, rec in pairs( BL.Live ) do if not rec.bad and rec.kind then list[ #list + 1 ] = { id = id, rec = rec } end end
	-- by kind: the order the server added them in, so the client gives each the same kind
	table.sort( list, function( a, b ) return ( a.rec.kind or 0 ) < ( b.rec.kind or 0 ) end )
	for _, e in ipairs( list ) do send( e.id, e.rec, ply ) end
end )

hook.Add( "PlayerDisconnected", "STHC_BonkLink", function( ply ) ready[ ply ] = nil end )

-- sthc_bonk_status: what the link knows, for when a piece won't place
concommand.Add( "sthc_bonk_status", function( ply )
	if IsValid( ply ) and not ply:IsListenServerHost() and not ply:IsSuperAdmin() then return end
	local function say( t ) if IsValid( ply ) then ply:PrintMessage( HUD_PRINTCONSOLE, t ) else print( t ) end end
	local F, L, LV = STHC.Furnish, STHC.Lots, STHC.Living
	say( "[Bonk Link] version " .. BL.VERSION .. ", " .. ( BL.Enabled() and "on" or "off (single player, or sthc_bonk_link 1 as a listen server's host)" )
		.. ", Bonk " .. ( file.Exists( BL.DIR .. "stamp.txt", "DATA" ) and "linked" or "not linked" ) .. ", " .. #readyPlayers() .. " player(s) getting pieces" )
	for id, rec in SortedPairs( BL.Live ) do
		local model = "sthc:living_" .. id
		local def = F and F.Builtins and F.Builtins[ model ]
		local ents_, saved = 0, 0
		for _, lot in pairs( L and L.GetAll and L.GetAll() or {} ) do
			local d = F.GetData( lot, false )
			for key, r in pairs( d and d.items or {} ) do
				if istable( r ) and r.m == model then
					saved = saved + 1
					if IsValid( F.Ents and F.Ents[ lot.id ] and F.Ents[ lot.id ][ key ] ) then ents_ = ents_ + 1 end
				end
			end
		end
		say( string.format( "  %s: %s, kind %s, update %d, listed %s, can be placed %s, in the catalog %s, %d placed (%d in the world)",
			id, rec.bad and "SKIPPED (see the line above it in the console)" or "ok", tostring( rec.kind or LV.KindOf[ model ] ), rec.rev or 0,
			def and "yes" or "NO", ( def and def.Spawn ) and "yes" or "NO", F.IsAllowed( model ) and "yes" or "NO", saved, ents_ ) )
	end
	if next( BL.Live ) == nil then say( "  no pieces yet: link Bonk (File > Link to Garry's Mod) with a piece open" ) end
end, nil, "Bonk Link: the live pieces and whether they can be placed" )
