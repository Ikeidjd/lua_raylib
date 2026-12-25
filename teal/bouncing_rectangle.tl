package.path = package.path .. ";./teal/?.lua;./teal/?.tl"
require("jon")

local function f(n: table, prefix: string)
    print(prefix, n)
    prefix = prefix .. "."

    for k, v in pairs(n) do
        if v ~= n and v is table then f(v, prefix .. tostring(k))
        else print(prefix .. tostring(k), v) end
    end
end

local function random_color(): jon.Color
    return jon.types.new_color(math.random(0, 255), math.random(0, 255), math.random(0, 255))
end

local rect: jon.Rect

local velocity: jon.Vec2
local gravity: number

local src_color: jon.Color
local dst_color: jon.Color
local t: number
local vt: number

function jon.on_load()
    jon.window.init(600, 600, "Cool Game")
    f(jon as table, "jon")

    local width = jon.window.get_width() // 4
    local height = jon.window.get_height() // 4
    rect = jon.types.new_rect((jon.window.get_width() - width) / 2, (jon.window.get_height() - height) / 2, width, height)

    velocity = jon.types.new_vec2(jon.window.get_width() / 2, 0.0)
    gravity = jon.window.get_height() * 3

    src_color = random_color()
    dst_color = random_color()
    t = 0.0
    vt = 0.5
end

function jon.on_update(delta: number)
    rect.x = rect.x + velocity.x * delta

    if rect.x < 0 then
        rect.x = 0
        velocity.x = -velocity.x
    elseif rect.x + rect.w > jon.window.get_width() then
        rect.x = jon.window.get_width() - rect.w
        velocity.x = -velocity.x
    end

    velocity.y = velocity.y + gravity * delta
    rect.y = rect.y + velocity.y * delta

    if rect.y + rect.h > jon.window.get_height() then
        rect.y = jon.window.get_height() - rect.h
        velocity.y = -gravity * 0.5
    end

    t = t + vt * delta
    if t >= 1 then
        t = 0
        src_color = dst_color
        dst_color = random_color()
    end
end

function jon.on_draw()
    local color = jon.types.new_color(
        math.floor(jon.math.lerp(src_color.r, dst_color.r, t)),
        math.floor(jon.math.lerp(src_color.g, dst_color.g, t)),
        math.floor(jon.math.lerp(src_color.b, dst_color.b, t))
    )

    jon.draw.rect(rect, color)
end
