package.path = package.path .. ";./teal/?.lua;./teal/?.tl"

local tl = require("tl")
tl.loader()

require("flappy_bird")
