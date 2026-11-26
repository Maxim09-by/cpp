#include "sprite.hpp"

#include "display.hpp"

void tick_sprites(Sprite (&sprites)[SPRITE_COUNT]) {
    for (Sprite& sprite : sprites) {
        if (!sprite.alive) continue;

        int nx = static_cast<int>(sprite.x) + sprite.vx;
        int ny = static_cast<int>(sprite.y) + sprite.vy;

        if (nx < 0) {
            nx = 0;
            sprite.vx = static_cast<std::int8_t>(-sprite.vx);
        } else if (nx >= SCREEN_WIDTH) {
            nx = SCREEN_WIDTH - 1;
            sprite.vx = static_cast<std::int8_t>(-sprite.vx);
        }

        if (ny < 0) {
            ny = 0;
            sprite.vy = static_cast<std::int8_t>(-sprite.vy);
        } else if (ny >= SCREEN_HEIGHT) {
            ny = SCREEN_HEIGHT - 1;
            sprite.vy = static_cast<std::int8_t>(-sprite.vy);
        }

        sprite.x = static_cast<std::uint8_t>(nx);
        sprite.y = static_cast<std::uint8_t>(ny);
    }
}
