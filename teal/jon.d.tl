global record jon
    load: function()
    update: function(delta: number)
    draw: function()

    record window
        init: function(width: number, height: number, title?: string)
        init: function()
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

    record graphics
        rect: function(rect: Rect, color: Color)
    end
end
