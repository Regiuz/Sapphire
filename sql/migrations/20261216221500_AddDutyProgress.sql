ALTER TABLE `charainfo`
  ADD COLUMN `DutyUnlocks` binary(66) DEFAULT NULL,
  ADD COLUMN `DutyClears` binary(66) DEFAULT NULL;
