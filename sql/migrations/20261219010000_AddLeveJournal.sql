ALTER TABLE `charainfo`
  ADD COLUMN `LeveJournal` varbinary(160) DEFAULT NULL,
  ADD COLUMN `LeveHistory` binary(200) DEFAULT NULL,
  ADD COLUMN `LeveRefresh` int unsigned NOT NULL DEFAULT 0,
  ADD COLUMN `LeveAllowances` tinyint unsigned NOT NULL DEFAULT 0;
