CREATE TABLE IF NOT EXISTS jumbo_winners (
    draw_id      INT UNSIGNED    NOT NULL,
    character_id BIGINT UNSIGNED NOT NULL,
    name         VARCHAR(32)     NOT NULL,
    winning      INT UNSIGNED    NOT NULL,
    PRIMARY KEY (draw_id, character_id)
) ENGINE = InnoDB DEFAULT CHARSET = utf8mb4;
