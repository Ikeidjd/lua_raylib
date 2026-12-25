require("jon")

local bird = {
    sprite = jon.types.new_image("./res/bird.png"),
    pos = jon.types.new_vec2(0, 0),
    vel_y = 0.0,
    acc_y = 100.0,
}

function jon.on_load()
    jon.window.init(640, 360, "Flappy Bird")
    bird.pos.x = 75
    bird.pos.y = (jon.window.get_height() - bird.sprite:get_height()) / 2
end

function jon.on_update(delta: number)
    bird.vel_y = bird.vel_y + bird.acc_y * delta
    bird.pos.y = bird.pos.y + bird.vel_y * delta

    if jon.keyboard.is_just_pressed("SPACE") then
        bird.vel_y = -bird.acc_y * 1.5
    end
end

function jon.on_draw()
    jon.draw.image(bird.sprite, bird.pos)
end
