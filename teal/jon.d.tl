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
        init: function(width: number, height: number, title?: string): window
        init: function(): window

        -- The values passed to init
        get_init_width: function(): integer
        get_init_height: function(): integer
        set_init_width: function(init_width: integer): window
        set_init_height: function(init_height: integer): window

        -- The values accounting for user resizing
        get_width: function(): integer
        get_height: function(): integer
        set_width: function(width: integer): window
        set_height: function(height: integer): window

        is_resizable: function(): boolean
        set_resizable: function(b: boolean): window
    end

    record draw
        rect: function(rect: Rect, color?: Color)
        image: function(image: Image, pos: Vec2, scale?: Vec2, rotation?: number, color?: Color)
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

    enum Key
        "NULL"
        "APOSTROPHE"
        "COMMA"
        "MINUS"
        "PERIOD"
        "SLASH"
        "ZERO"
        "ONE"
        "TWO"
        "THREE"
        "FOUR"
        "FIVE"
        "SIX"
        "SEVEN"
        "EIGHT"
        "NINE"
        "SEMICOLON"
        "EQUAL"
        "A"
        "B"
        "C"
        "D"
        "E"
        "F"
        "G"
        "H"
        "I"
        "J"
        "K"
        "L"
        "M"
        "N"
        "O"
        "P"
        "Q"
        "R"
        "S"
        "T"
        "U"
        "V"
        "W"
        "X"
        "Y"
        "Z"
        "LEFT_BRACKET"
        "BACKSLASH"
        "RIGHT_BRACKET"
        "GRAVE"
        "SPACE"
        "ESCAPE"
        "ENTER"
        "TAB"
        "BACKSPACE"
        "INSERT"
        "DELETE"
        "RIGHT"
        "LEFT"
        "DOWN"
        "UP"
        "PAGE_UP"
        "PAGE_DOWN"
        "HOME"
        "END"
        "CAPS_LOCK"
        "SCROLL_LOCK"
        "NUM_LOCK"
        "PRINT_SCREEN"
        "PAUSE"
        "F1"
        "F2"
        "F3"
        "F4"
        "F5"
        "F6"
        "F7"
        "F8"
        "F9"
        "F10"
        "F11"
        "F12"
        "LEFT_SHIFT"
        "LEFT_CONTROL"
        "LEFT_ALT"
        "LEFT_SUPER"
        "RIGHT_SHIFT"
        "RIGHT_CONTROL"
        "RIGHT_ALT"
        "RIGHT_SUPER"
        "KB_MENU"
        "KP_0"
        "KP_1"
        "KP_2"
        "KP_3"
        "KP_4"
        "KP_5"
        "KP_6"
        "KP_7"
        "KP_8"
        "KP_9"
        "KP_DECIMAL"
        "KP_DIVIDE"
        "KP_MULTIPLY"
        "KP_SUBTRACT"
        "KP_ADD"
        "KP_ENTER"
        "KP_EQUAL"
        "BACK"
        "MENU"
        "VOLUME_UP"
        "VOLUME_DOWN"
    end

    record keyboard
        is_just_pressed: function(key: Key): boolean
        is_just_released: function(key: Key): boolean
        is_held: function(key: Key): boolean
        is_repeat: function(key: Key): boolean
    end
end
