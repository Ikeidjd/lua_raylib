function jon.load()
    print("Hello, world!")
end

function jon.update(delta)
    print("Help! I am stuck in an infinite loop!")
    print("FPS = " .. math.floor(1 / delta + 0.5))
end
