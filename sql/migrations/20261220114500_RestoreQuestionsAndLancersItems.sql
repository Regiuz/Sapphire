-- Questions and Lancers (65974). At Mistalle's Lance the client reads
-- Fullflower mead from BH. Older saves show a bottle of spoken blood in BL.
UPDATE `charaquest`
SET `Variables_1` = 16
WHERE `QuestId` = 438 AND `Sequence` = 5 AND `Variables_1` IN (0, 1);

-- Move only the misplaced balloon fingers from CH to BL, including partial hunts.
UPDATE `charaquest`
SET `Variables_1` = (`Variables_1` & 240) | (`Variables_2` >> 4),
    `Variables_2` = `Variables_2` & 15
WHERE `QuestId` = 438 AND `Sequence` IN (8, 9)
  AND (`Variables_1` & 15) = 0 AND (`Variables_2` >> 4) BETWEEN 1 AND 6;
