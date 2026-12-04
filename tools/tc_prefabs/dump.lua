SERVER, CLIENT = false, true
local Vec = {} Vec.__index = Vec
function Vector( x, y, z ) return setmetatable( { x = x or 0, y = y or 0, z = z or 0 }, Vec ) end
Vec.__add = function( a, b ) return Vector( a.x + b.x, a.y + b.y, a.z + b.z ) end
function Angle() return {} end
function Color( r, g, b, a ) return { r = r, g = g, b = b, a = a or 255 } end
function istable( t ) return type( t ) == "table" end
function isstring( t ) return type( t ) == "string" end
function isnumber( t ) return type( t ) == "number" end
function isfunction( t ) return type( t ) == "function" end
function IsValid( e ) return e ~= nil end
math.Round = function( x, d ) local m = 10 ^ ( d or 0 ) return math.floor( x * m + 0.5 ) / m end
math.Clamp = function( x, a, b ) return math.max( a, math.min( b, x ) ) end
table.Copy = function( t ) local o = {} for k, v in pairs( t ) do o[ k ] = type( v ) == "table" and table.Copy( v ) or v end return o end
table.HasValue = function( t, v ) for _, x in pairs( t ) do if x == v then return true end end return false end
hook = { Add = function() end, Run = function() end }
concommand = { Add = function() end }
net = setmetatable( {}, { __index = function() return function() end end } )
util = setmetatable( {}, { __index = function() return function() end end } )
timer = setmetatable( {}, { __index = function() return function() end end } )
unpack = unpack or table.unpack
bit = bit or require( "bit" )
CreateConVar = function() return { GetBool = function() return false end, GetInt = function() return 0 end, GetFloat = function() return 0 end } end
setmetatable( _G, { __index = function( _, k ) if k:match( "^FCVAR" ) or k:match( "^[A-Z_]+$" ) then return 0 end end } )
STHC = { Config = { CellSize = 64, WallHeight = 128, WallThickness = 8 }, RegisterModule = function() end }
local ok, err = xpcall( function() assert( loadfile( "sh_walls.lua" ) )() end, debug.traceback )
if not ok then io.stderr:write( err, "\n" ) end
local W = STHC.Walls
local function js( v, ind )
	local t = type( v )
	if t == "table" then
		if getmetatable( v ) == Vec then return ( "[%s,%s,%s]" ):format( v.x, v.y, v.z ) end
		if #v > 0 or next( v ) == nil then local o = {} for i, x in ipairs( v ) do o[ i ] = js( x ) end return "[" .. table.concat( o, "," ) .. "]" end
		local o = {} for k, x in pairs( v ) do if type( x ) ~= "function" then o[ #o + 1 ] = ( "%q:%s" ):format( tostring( k ), js( x ) ) end end
		table.sort( o ) return "{" .. table.concat( o, "," ) .. "}"
	elseif t == "string" then return ( "%q" ):format( v ) elseif t == "boolean" or t == "number" then return tostring( v ) end
	return "null"
end
local out = {}
for _, kind in ipairs( W.OpeningOrder ) do
	local d = W.Openings[ kind ]
	local e = { kind = kind, def = d, casing = W.CasingBoxes( d ), mullions = W.MullionBoxes( d ) }
	if d.isDoor then
		local okk, lv = pcall( W.DoorLeavesStraight, { type = kind, dir = 0 }, d )
		e.leaves = okk and lv or tostring( lv )
		e.leafSize = { W.DoorLeafSize( kind ) }
		local s = W.DoorStyles[ d.style or "" ]
		if s then
			e.style = s
			e.uv, e.lites = {}, {}
			for i = 1, d.leaves do
				e.uv[ i ] = { W.DoorLeafUV( s.id, i ) }
				e.lites[ i ] = W.LeafLites( s.id, i, e.leafSize[1], e.leafSize[2], W.DoorHingeBack )
			end
			if s.knob3d then e.knob = W.KnobBoxes( e.leafSize[1], e.leafSize[3] ) end
		end
	end
	out[ #out + 1 ] = js( e )
end
print( "{\"back\":" .. W.DoorHingeBack .. ",\"layouts\":" .. js( W.DoorLayouts ) .. ",\"woods\":" .. js( W.DoorWoods ) .. ",\"garage\":" .. js{ sections = W.GarageSections, t = W.GarageT } .. ",\"items\":[\n" .. table.concat( out, ",\n" ) .. "\n]}" )
