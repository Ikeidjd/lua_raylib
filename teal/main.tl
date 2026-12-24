package.path = package.path .. ";./teal/?.lua;./teal/?.tl"
require("jon")

local window = {
    width = 600,
    height = 600,
    title = "Cool Game",
}

local function f(n: table, prefix: string)
    for k, v in pairs(n) do
        if v is table then f(v, prefix .. tostring(k) .. ".")
        else print(prefix .. tostring(k), v) end
    end
end

local function random_color(): jon.Color
    return jon.Color.new(math.random(0, 255), math.random(0, 255), math.random(0, 255))
end

local function lerp(src: number, dst: number, t: number): number
    return src * (1 - t) + dst * t
end

function jon.load()
    jon.window.init(window.width, window.height, window.title)
    if true then f(jon as table, "jon.") end
end

local velocity = {
    x = window.width / 2,
    y = 0.0,
}
local gravity = window.height * 3

local width = window.width // 4
local height = window.height // 4
local rect = jon.Rect.new((window.width - width) / 2, (window.height - height) / 2, width, height)

local src_color = random_color()
local dst_color = random_color()
local t = 0.0
local dt = 0.5

function jon.update(delta: number)
    rect.x = rect.x + velocity.x * delta

    if rect.x < 0 then
        rect.x = 0
        velocity.x = -velocity.x
    elseif rect.x + rect.w > window.width then
        rect.x = window.width - rect.w
        velocity.x = -velocity.x
    end

    velocity.y = velocity.y + gravity * delta
    rect.y = rect.y + velocity.y * delta

    if rect.y + rect.h > window.height then
        rect.y = window.height - rect.h
        velocity.y = -gravity * 0.5
    end

    t = t + dt * delta
    if t >= 1 then
        t = 0
        src_color = dst_color
        dst_color = random_color()
    end
end

function jon.draw()
    local color = jon.Color.new(
        math.floor(lerp(src_color.r, dst_color.r, t)),
        math.floor(lerp(src_color.g, dst_color.g, t)),
        math.floor(lerp(src_color.b, dst_color.b, t))
    )

    jon.graphics.rect(rect, color)
end
