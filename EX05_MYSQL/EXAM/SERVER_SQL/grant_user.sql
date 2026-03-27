-- ==========================================================
-- 팀원 4명 계정에 권한 부여 
-- ProjectDB        : 팀의 Database이름으로 변경
-- DB_NAME.TB_NAME  : 특정 DB에 특정 TABLE 
-- DB_NAME.*        : 특정 DB에 모든 TABLE 
-- ===========================================================
-- GRANT ALL PRIVILEGES ON DB이름.* TO '사용자ID'@'사용자IP';
GRANT ALL PRIVILEGES ON ProjectDB.* TO 'user1'@'203.0.113.10';
GRANT ALL PRIVILEGES ON ProjectDB.* TO 'user2'@'203.0.113.11';
GRANT ALL PRIVILEGES ON ProjectDB.* TO 'user3'@'203.0.113.12';
GRANT ALL PRIVILEGES ON ProjectDB.* TO 'user4'@'203.0.113.13';
GRANT ALL PRIVILEGES ON ProjectDB.* TO 'user4'@'203.0.113.13';

FLUSH PRIVILEGES;


-- GRANT ALL PRIVILEGES ON ProjectDB.* TO 'user1'@'%';
-- GRANT ALL PRIVILEGES ON ProjectDB.* TO 'user2'@'%';
-- GRANT ALL PRIVILEGES ON ProjectDB.* TO 'user3'@'%';
-- GRANT ALL PRIVILEGES ON ProjectDB.* TO 'user4'@'%';

-- FLUSH PRIVILEGES;
