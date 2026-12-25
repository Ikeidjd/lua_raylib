global record jon
    on_load: function()
    on_update: function(delta: number)
    on_draw: function()

    record Vec2
        x: number
        y: number
    end

    record Rect
        x: number
        y: number
        w: number
        h: number
    end

    record Color
        r: integer
        g: integer
        b: integer
        a: integer
    end

    record Image
        get_width: function(self): integer
        get_height: function(self): integer
    end

    record window
        init: function(width: number, height: number, title?: string)
        init: function()

        get_width: function(): integer
        get_height: function(): integer
    end

    record draw
        rect: function(rect: Rect, color?: Color)
        image: function(image: Image, pos: Vec2, color?: Color)
    end

    record types
        new_vec2: function(x: number, dst: number): jon.Vec2
        new_rect: function(x: number, y: number, w: number, h: number): Rect
        new_color: function(r: integer, g: integer, b: integer, a?: integer): Color
        new_image: function(file_path: string): Image
    end

    record math
        lerp: function(src: number, dst: number, t: number): number
    end
end
