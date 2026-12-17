-- Leia's Legacy (65697) stores its low 16-bit quest ID and the interview bits in UI8F.
-- Keep uncompleted interviews and unrelated bits intact.
UPDATE `charaquest`
SET `Variables_5` = `Variables_5` & 31
WHERE `QuestId` = 161 AND `Sequence` IN (2, 3, 4) AND (`Variables_5` & 224) <> 0;
