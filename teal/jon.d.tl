global record jon
    on_load: function()
    on_update: function(delta: number)
    on_draw: function()

    record window
        init: function(width: number, height: number, title?: string)
        init: function()

        get_width: function(): integer
        get_height: function(): integer
    end

    record Rect
        x: number
        y: number
        w: number
        h: number

        new: function(x: number, y: number, w: number, h: number): self
    end

    record Color
        r: integer
        g: integer
        b: integer
        a: integer

        new: function(r: integer, g: integer, b: integer, a?: integer): self
    end

    record draw
        rect: function(rect: Rect, color?: Color)
    end

    record Vec2
        x: number
        y: number
    end

    record math
        lerp: function(src: number, dst: number, t: number): number
        vec2: function(x: number, dst: number): jon.Vec2
    end
end
