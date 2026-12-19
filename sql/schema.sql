CREATE TABLE IF NOT EXISTS monitor_version (
    version    INTEGER NOT NULL,
    created_at INTEGER,
    updated_at INTEGER
);

CREATE TABLE IF NOT EXISTS axis_point (
    id              INTEGER PRIMARY KEY AUTOINCREMENT,
    axisId          INTEGER NOT NULL,
    timestamp       INTEGER NOT NULL,
    axisFaultCode   INTEGER DEFAULT 0,
    driverFaultCode INTEGER DEFAULT 0,
    negLimitStatus  INTEGER DEFAULT 0,
    posLimitStatus  INTEGER DEFAULT 0,
    homeStatus      INTEGER DEFAULT 0,
    position        REAL DEFAULT 0,
    speed           REAL DEFAULT 0,
    followingError  REAL DEFAULT 0
);

CREATE TABLE IF NOT EXISTS camera_point (
    id           INTEGER PRIMARY KEY AUTOINCREMENT,
    cameraId     INTEGER NOT NULL,
    timestamp    INTEGER NOT NULL,
    faultCode    INTEGER DEFAULT 0,
    shotCount    INTEGER DEFAULT 0,
    doneCount    INTEGER DEFAULT 0,
    timeoutCount INTEGER DEFAULT 0
);

CREATE TABLE IF NOT EXISTS claw_point (
    id          INTEGER PRIMARY KEY AUTOINCREMENT,
    clawId      INTEGER NOT NULL,
    timestamp   INTEGER NOT NULL,
    faultCode   INTEGER DEFAULT 0,
    initialized INTEGER DEFAULT 0,
    clamped     INTEGER DEFAULT 0,
    released    INTEGER DEFAULT 0
);

CREATE TABLE IF NOT EXISTS mouth_point (
    id          INTEGER PRIMARY KEY AUTOINCREMENT,
    mouthId     INTEGER NOT NULL,
    timestamp   INTEGER NOT NULL,
    faultCode   INTEGER DEFAULT 0,
    sucked      INTEGER DEFAULT 0,
    blown       INTEGER DEFAULT 0,
    retracted   INTEGER DEFAULT 0,
    timeout     INTEGER DEFAULT 0
);

INSERT OR IGNORE INTO monitor_version (version, created_at, updated_at)
VALUES (1, strftime('%s','now'), strftime('%s','now'));

