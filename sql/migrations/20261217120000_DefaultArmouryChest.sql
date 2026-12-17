ALTER TABLE `charainfo` ALTER COLUMN `EquipDisplayFlags` SET DEFAULT 16;

UPDATE `charainfo`
SET `EquipDisplayFlags` = COALESCE(`EquipDisplayFlags`, 0) | 16;
