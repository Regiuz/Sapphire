ALTER TABLE freecompany ADD COLUMN RosterOwnerId BIGINT UNSIGNED NOT NULL DEFAULT 0;
UPDATE freecompany SET RosterOwnerId = MasterCharacterId
WHERE (MasterCharacterId >> 48) <> 0x7FFC;
