--[[-------------------------------------------------------------------------
	STHC Bonk Link (shared): a companion addon for Steventechno's Towns &
	Cities, kept apart from the real addon. Install it only on the computer
	you make pieces on; it never changes STHC's own files.

	A live link with Bonk! Model Prop-Inator! T&C Edition. While a piece is
	being made in Bonk, Bonk writes it into this computer's
	garrysmod/data/bonk_link/ and the piece updates in the game as it's
	edited: every copy already placed changes in place.

	  data/bonk_link/stamp.txt          Bonk bumps it after every write
	  data/bonk_link/pieces/<id>.txt    one piece: the LV.AddCustomPiece table
	                                    as a plain Lua table literal (data only)
	  data/bonk_link/to_bonk.txt        the game bumps it: "bring Bonk forward"
	  data/bonk_link/game.txt           the game's status, for Bonk to show

	Only for the person making the piece: single player, or the host of a
	listen server with sthc_bonk_link 1. On a dedicated server it does
	nothing. The host's server reads the files and sends the pieces to the
	players on it (late joiners too), so everyone agrees on the kinds.

	The files are never run as code: BL.ParseTable reads only tables,
	strings, numbers and booleans, and BL.Apply checks the piece's shape
	before handing it to LV.AddCustomPiece.
---------------------------------------------------------------------------]]

STHC.BonkLink = STHC.BonkLink or {}
local BL = STHC.BonkLink

BL.VERSION = 2
BL.DIR = "bonk_link/"
BL.Live = BL.Live or {}     -- [ id ] = { text = literal, rev = n, order = n }
BL.Seq = BL.Seq or 0
BL.MAX_TEXT = 16 * 1024 * 1024

BL.CVar = CreateConVar( "sthc_bonk_link", "0", FCVAR_ARCHIVE + FCVAR_REPLICATED,
	"Listen server host: show the pieces being made in Bonk live (single player always does)" )

-- Is the link on for this game? Single player always; a listen server when its host asked for it.
function BL.Enabled()
	if game.SinglePlayer() then return true end
	if game.IsDedicated() then return false end
	return BL.CVar:GetBool()
end

-------------------------------------------------------------------------
-- A Lua table literal, read as data. Returns the table, or nil and why.
-------------------------------------------------------------------------
local sbyte, ssub, sfind, smatch = string.byte, string.sub, string.find, string.match
local ESC = { n = "\n", t = "\t", r = "\r", [ "\\" ] = "\\", [ '"' ] = '"', [ "'" ] = "'", a = "\a", b = "\b", f = "\f", v = "\v", [ "\n" ] = "\n" }

function BL.ParseTable( s )
	if not isstring( s ) then return nil, "no text" end
	if #s > BL.MAX_TEXT then return nil, "too big" end
	local i, n = 1, #s
	local function skip()
		while i <= n do
			local c = sbyte( s, i )
			if c == 32 or c == 9 or c == 10 or c == 13 then
				i = i + 1
			elseif c == 45 and sbyte( s, i + 1 ) == 45 then   -- -- comment, to the end of the line
				local e = sfind( s, "\n", i, true )
				i = e and e + 1 or n + 1
			else
				return
			end
		end
	end
	local value
	local function str()
		local q = ssub( s, i, i )
		i = i + 1
		local out = {}
		while i <= n do
			local c = ssub( s, i, i )
			if c == q then i = i + 1 return table.concat( out ) end
			if c == "\n" then error( "line break in a string", 0 ) end
			if c == "\\" then
				local d = ssub( s, i + 1, i + 1 )
				if ESC[ d ] then
					out[ #out + 1 ] = ESC[ d ]
					i = i + 2
				elseif smatch( d, "%d" ) then
					local digits = smatch( s, "^%d%d?%d?", i + 1 )
					local v = tonumber( digits )
					if v > 255 then error( "bad escape", 0 ) end
					out[ #out + 1 ] = string.char( v )
					i = i + 1 + #digits
				elseif d == "x" then
					local h = smatch( s, "^%x%x", i + 2 )
					if not h then error( "bad escape", 0 ) end
					out[ #out + 1 ] = string.char( tonumber( h, 16 ) )
					i = i + 4
				else
					error( "bad escape", 0 )
				end
			else
				local e = sfind( s, "[\\\n" .. q .. "]", i )
				if not e then error( "unfinished string", 0 ) end
				out[ #out + 1 ] = ssub( s, i, e - 1 )
				i = e
			end
		end
		error( "unfinished string", 0 )
	end
	local function tbl( depth )
		if depth > 32 then error( "nested too deep", 0 ) end
		i = i + 1   -- {
		local t, ai = {}, 1
		while true do
			skip()
			local c = ssub( s, i, i )
			if c == "}" then i = i + 1 return t end
			if c == "" then error( "unfinished table", 0 ) end
			if c == "[" then
				i = i + 1
				skip()
				local k = value( depth )
				skip()
				if ssub( s, i, i ) ~= "]" then error( "expected ]", 0 ) end
				i = i + 1
				skip()
				if ssub( s, i, i ) ~= "=" then error( "expected =", 0 ) end
				i = i + 1
				skip()
				if k == nil then error( "nil key", 0 ) end
				t[ k ] = value( depth )
			else
				local name = smatch( s, "^[%a_][%w_]*", i )
				local after = name and smatch( s, "^%s*=", i + #name )
				if name and after and name ~= "true" and name ~= "false" and name ~= "nil" then
					i = i + #name + #after
					skip()
					t[ name ] = value( depth )
				else
					t[ ai ] = value( depth )
					ai = ai + 1
				end
			end
			skip()
			c = ssub( s, i, i )
			if c == "," or c == ";" then i = i + 1
			elseif c ~= "}" then error( "expected , or } at " .. i, 0 ) end
		end
	end
	value = function( depth )
		skip()
		local c = ssub( s, i, i )
		if c == "{" then return tbl( depth + 1 ) end
		if c == '"' or c == "'" then return str() end
		local num = smatch( s, "^%-?%d+%.?%d*[eE][%+%-]?%d+", i ) or smatch( s, "^%-?%d+%.?%d*", i ) or smatch( s, "^%-?%.%d+", i )
		if num then i = i + #num return tonumber( num ) end
		if ssub( s, i, i + 3 ) == "true" then i = i + 4 return true end
		if ssub( s, i, i + 4 ) == "false" then i = i + 5 return false end
		if ssub( s, i, i + 2 ) == "nil" then i = i + 3 return nil end
		error( "unexpected " .. ( c == "" and "end" or c ) .. " at " .. i, 0 )
	end
	local ok, res = pcall( function()
		skip()
		if ssub( s, i, i ) ~= "{" then error( "not a table", 0 ) end
		local t = tbl( 0 )
		skip()
		if i <= n then error( "text after the table", 0 ) end
		return t
	end )
	if not ok then return nil, res end
	return res
end

-- Furnish shows the icon Bonk wrote for a live piece (STHC's catalogue
-- otherwise looks for the exported one, which isn't there yet)
function BL.FixIcons()
	local F = STHC.Furnish
	if not ( F and F.Builtins and BL.Icons ) then return end
	for model, icon in pairs( BL.Icons ) do
		if F.Builtins[ model ] and icon then F.Builtins[ model ].icon = icon end
	end
	F.Catalog = nil
end

-------------------------------------------------------------------------
-- Check a piece from Bonk and add it (or update it in place).
-- Returns the LV item, or nil and why.
-------------------------------------------------------------------------
local function allNumbers( t, min, max )
	if not istable( t ) or #t < min or #t > max then return false end
	for _, v in ipairs( t ) do if not isnumber( v ) then return false end end
	return true
end

function BL.Check( def )
	if not istable( def ) then return "not a table" end
	if not isstring( def.id ) or not smatch( def.id, "^bk_[%w_]+$" ) or #def.id > 96 then return "the piece id must be bk_<letters, numbers, _>" end
	if not istable( def.parts ) or #def.parts == 0 then return "no parts" end
	for _, p in ipairs( def.parts ) do
		if not ( istable( p ) and isstring( p.mat ) and isstring( p.role ) and istable( p.faces ) ) then return "a part without mat, role or faces" end
		for _, f in ipairs( p.faces ) do
			if not ( istable( f ) and allNumbers( f.n, 3, 3 ) and istable( f.v ) and #f.v >= 3 ) then return "a face without a normal or 3 corners" end
			for _, v in ipairs( f.v ) do
				if not allNumbers( v, 3, 5 ) then return "a corner that isn't x, y, z (u, v)" end
			end
		end
	end
	for _, h in ipairs( def.hulls or {} ) do
		if not ( istable( h ) and istable( h.pts ) ) then return "a hull without points" end
		for _, p in ipairs( h.pts ) do if not allNumbers( p, 3, 3 ) then return "a hull point that isn't x, y, z" end end
	end
	for k, m in pairs( def.materials or {} ) do
		if not ( isstring( k ) and istable( m ) and isstring( m.vmt ) ) then return "a material without a vmt" end
	end
	for _, st in ipairs( def.styles or {} ) do
		if not istable( st ) then return "a style that isn't a table" end
	end
	if def.icon ~= nil and not isstring( def.icon ) then return "the icon isn't a path" end
	if def.tab ~= nil and def.tab ~= "cities" then return "the tab must be cities or left out" end
	if def.cat ~= nil and not ( isstring( def.cat ) and smatch( def.cat, "^[%w_]+$" ) and #def.cat <= 48 ) then return "the room id must be letters, numbers and _" end
	if def.room ~= nil then
		if not ( istable( def.room ) and isstring( def.room.name ) and #def.room.name <= 64 ) then return "a custom room without a name" end
		if def.room.icon ~= nil and not ( isstring( def.room.icon ) and smatch( def.room.icon, "^icon16/[%w_]+%.png$" ) ) then return "the room icon must be icon16/<name>.png" end
	end
	return nil
end

-- A room the piece names that Towns & Cities doesn't have yet: a Furnish
-- room (after the last one, before Other) or a category of Build > Cities
function BL.EnsureRoom( def )
	local room = def.room
	if not ( room and def.cat ) then return end
	local icon = room.icon or ( def.tab == "cities" and "icon16/building.png" or "icon16/folder.png" )
	if def.tab == "cities" then
		local CT = STHC.Cities
		if not ( CT and CT.AddCategory ) then return end
		for _, c in ipairs( CT.Categories or {} ) do if c.id == def.cat then return end end
		CT.AddCategory( { id = def.cat, name = room.name, icon = icon, order = 90, always = true } )
		return
	end
	local F = STHC.Furnish
	if not ( F and F.Categories ) then return end
	F.CategoryById = F.CategoryById or {}
	if F.CategoryById[ def.cat ] then return end
	local at = #F.Categories + 1
	for i, c in ipairs( F.Categories ) do if c.id == "misc" then at = i break end end
	local c = { id = def.cat, name = room.name, icon = icon, keys = {} }
	table.insert( F.Categories, at, c )
	F.CategoryById[ def.cat ] = c
end

-------------------------------------------------------------------------
-- Towns & Cities' own list of living pieces (LV.RegisterBuiltins) makes
-- every catalogue entry afresh, without what the living module adds once at
-- load: Spawn and Check on the server (no Spawn = a click places nothing,
-- for every living piece), the ghost, preview and placement on the client.
-- So whoever calls it once the game is up (this link, a Lua refresh of an
-- exported piece), the entries get those back straight after.
-------------------------------------------------------------------------
function BL.WrapRegister()
	local LV = STHC.Living
	if not ( LV and LV.RegisterBuiltins ) or LV.RegisterBuiltins == BL.Register then return end
	local base = LV.RegisterBuiltins
	BL.Register = function( ... )
		local r = base( ... )
		if SERVER and LV.SetupServer then LV.SetupServer() end
		if CLIENT and LV.SetupClient then LV.SetupClient() end
		-- and the live pieces their pictures (the base names the exported ones)
		local F = STHC.Furnish
		for model, icon in pairs( BL.Icons or {} ) do
			if F and F.Builtins and F.Builtins[ model ] then F.Builtins[ model ].icon = icon end
		end
		return r
	end
	LV.RegisterBuiltins = BL.Register
end

-- What of a piece shapes its catalogue entry (name, room, footprint,
-- styles...): everything but its geometry, materials and picture. While
-- this stays the same an edit only swaps the shape, and nothing is listed again.
local function ser( v, out )
	if istable( v ) then
		local keys = {}
		for k in pairs( v ) do keys[ #keys + 1 ] = k end
		table.sort( keys, function( a, b ) return tostring( a ) < tostring( b ) end )
		out[ #out + 1 ] = "{"
		for _, k in ipairs( keys ) do
			out[ #out + 1 ] = tostring( k ) .. "="
			ser( v[ k ], out )
			out[ #out + 1 ] = ";"
		end
		out[ #out + 1 ] = "}"
	else
		out[ #out + 1 ] = type( v ) .. ":" .. tostring( v )
	end
end

local NOT_ENTRY = { parts = true, hulls = true, materials = true, icon = true }
function BL.EntrySig( def )
	local t = {}
	for k, v in pairs( def ) do if not NOT_ENTRY[ k ] then t[ k ] = v end end
	local out = {}
	ser( t, out )
	return table.concat( out )
end

BL.Sigs = BL.Sigs or {}     -- [ model ] = BL.EntrySig of the piece as it's listed

function BL.Apply( def )
	local LV, F = STHC.Living, STHC.Furnish
	if not ( LV and LV.AddCustomPiece ) then return nil, "this Towns & Cities has no custom pieces" end
	local why = BL.Check( def )
	if why then return nil, why end
	BL.WrapRegister()
	BL.EnsureRoom( def )

	local model = "sthc:living_" .. def.id
	local builtins = F and F.Builtins
	local entry = builtins and builtins[ model ]
	local sig = BL.EntrySig( def )
	-- only the shape, materials or picture changed: keep the entry as it is
	local same = entry ~= nil and BL.Sigs[ model ] == sig
		and ( not SERVER or entry.Spawn ~= nil ) and ( not CLIENT or entry.DrawGhost ~= nil )

	-- LV.AddCustomPiece lists every living piece again when the piece is
	-- already listed; with its entry out of sight for the call it doesn't,
	-- and the list is redone below, once, only when it has to be
	local room = def.room
	def.room = nil   -- not part of the piece itself
	if entry then builtins[ model ] = nil end
	local ok, it = pcall( LV.AddCustomPiece, def )
	if entry then builtins[ model ] = entry end
	def.room = room
	if not ok then return nil, "LV.AddCustomPiece: " .. tostring( it ) end
	if not it then return nil, "LV.AddCustomPiece refused it" end

	BL.Icons = BL.Icons or {}
	local iconWas = BL.Icons[ it.model ]
	BL.Icons[ it.model ] = def.icon
	if same then
		entry.Styles = LV.StylesFor( it.kind )
		if iconWas ~= def.icon then
			-- the picture's path changes when the picture does
			entry.icon = def.icon
			local e = F.ByModel and F.ByModel[ it.model ]
			if e then e.icon = def.icon end
			if CLIENT and def.tab == "cities" and STHC.Cities and STHC.Cities.Refresh then STHC.Cities.Refresh() end
		end
	elseif STHC.LoadedModules and LV.RegisterBuiltins then
		-- new, or its settings changed: list it in Furnish
		LV.RegisterBuiltins()   -- BL.Register: the entries get their spawn / ghost code and pictures back
		BL.Sigs[ it.model ] = sig
	end
	entry = builtins and builtins[ it.model ]
	if not entry then return nil, "Towns & Cities didn't list it (is the Furnish module there?)" end
	if SERVER and not entry.Spawn then return nil, "Towns & Cities gave it no spawn code, so a click would place nothing" end

	-- placed copies take the new collision on their next think
	for _, e in ipairs( ents.FindByClass( "sthc_living" ) ) do
		if IsValid( e ) and e.GetKind and e:GetKind() == it.kind then e.PhysKind = nil end
	end
	hook.Run( "STHC_BonkPieceUpdated", it )
	return it
end
