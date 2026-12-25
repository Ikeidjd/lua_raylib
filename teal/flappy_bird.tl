require("jon")

local bird = {
    sprite = jon.types.new_image("./res/bird.png"),
    pos = jon.types.new_vec2(0, 0),
    vel_y = 0.0,
    acc_y = 100.0,
}

function bird.update(delta: number)
    bird.vel_y = bird.vel_y + bird.acc_y * delta
    bird.pos.y = bird.pos.y + bird.vel_y * delta

    if jon.keyboard.is_just_pressed("SPACE") then
        bird.vel_y = -bird.acc_y * 1.5
    end
end

local record Pipe
    Sprite: jon.Image
    VelX: number

    x: number
    top_y: number
    bottom_y: number
end

Pipe.Sprite = jon.types.new_image("./res/pipe.png")
Pipe.VelX = bird.acc_y * 1.5

function Pipe.new(gap_y: number, gap_h: number): self
    local self: Pipe = {
        x = jon.window.get_init_width(),
        top_y = gap_y - Pipe.Sprite:get_height(),
        bottom_y = gap_y + gap_h,
    }

    return setmetatable(self, { __index = Pipe })
end

function Pipe.new_random(): self
    local min_size_of_pipe = Pipe.Sprite:get_height() // 8
    local gap_h = Pipe.Sprite:get_height() // 4
    local gap_y = math.random(min_size_of_pipe, jon.window.get_init_height() - min_size_of_pipe - gap_h)
    return Pipe.new(gap_y, gap_h)
end

function Pipe:update(delta: number)
    self.x = self.x - self.VelX * delta
    print(self.x, self.Sprite:get_width())
end

function Pipe:draw(scale: jon.Vec2)
    jon.draw.image(self.Sprite, jon.types.new_vec2(self.x, self.top_y), scale, math.pi)
    jon.draw.image(self.Sprite, jon.types.new_vec2(self.x, self.bottom_y), scale)
end

function Pipe:get_top_collider(): jon.Rect
    return jon.types.new_rect(self.x, self.top_y, self.Sprite:get_width(), self.Sprite:get_height())
end

function Pipe:get_bottom_collider(): jon.Rect
    return jon.types.new_rect(self.x, self.bottom_y, self.Sprite:get_width(), self.Sprite:get_height())
end

local pipes: {Pipe} = {}

local background = {
    sprite = jon.types.new_image("./res/background.png"),
    cutoff_point = -100.0,
    x = 0.0,
    vel_x = 50.0,
}

function background.update(delta: number)
    background.x = background.x - background.vel_x * delta

    if background.x < background.cutoff_point then
        -- This has the same effect as subtracting cutoff_point from x in a loop
        -- For example: if x == --250 and cutoff_point == -100.0:
        -- Loop: -250 - (-100) -> -150 - (-100) -> -50
        -- Modulo: (-(-250) % -(-100)) -> -(250 % 100) -> -50
        background.x = -((-background.x) % (-background.cutoff_point))
    end
end

function jon.on_load()
    jon.window.init(640, 360, "Flappy Bird")
        .set_width(jon.window.get_init_width() * 2)
        .set_height(jon.window.get_init_height() * 2)
        -- .set_resizable(true)

    bird.pos.x = 75
    bird.pos.y = (jon.window.get_init_height() - bird.sprite:get_height()) / 2

    pipes[#pipes + 1] = Pipe.new_random()
end

function jon.on_update(delta: number)
    delta = delta * 2
    background.update(delta)

    for _, pipe in ipairs(pipes) do
        pipe:update(delta)
    end

    if pipes[1].x + Pipe.Sprite:get_width() < 0 then
        table.remove(pipes, 1)
        pipes[#pipes + 1] = Pipe.new_random()
    end

    bird.update(delta)
end

function jon.on_draw()
    local scale = jon.types.new_vec2(jon.window.get_width() / jon.window.get_init_width(), jon.window.get_height() / jon.window.get_init_height())

    jon.draw.image(background.sprite, jon.types.new_vec2(0, 0), scale)

    for _, pipe in ipairs(pipes) do
        pipe:draw(scale)
    end

    jon.draw.image(bird.sprite, bird.pos, scale)
end
