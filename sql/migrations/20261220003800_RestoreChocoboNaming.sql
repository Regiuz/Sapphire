-- My Little Chocobo (66236–66238) used to carry the issuance count into naming.
-- Clear only that low nibble for characters still waiting to name their chocobo.
UPDATE `charaquest`
SET `Variables_0` = `Variables_0` & 240
WHERE `QuestId` IN (700, 701, 702) AND `Sequence` = 2 AND (`Variables_0` & 15) = 1;
