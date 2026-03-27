-- =========================================================
-- 팀원 4명 계정 추가 
-- * @'%' → 어떤 IP에서든 접속 가능 (외부 접속 허용)
-- * 내부망만 허용하려면 예: @'192.168.0.%' 로 변경
-- =========================================================

-- =========================================================
-- 계정 단위 IP 제한 + 윈도우 방화벽에서 IP 제한
-- ========================================================= 
-- CREATE USER '사용자계정'@'사용자IP'  IDENTIFIED BY '비밀번호';
CREATE USER 'user1'@'172.30.1.40' IDENTIFIED BY 'user1';
CREATE USER 'user2'@'172.30.1.42' IDENTIFIED BY 'user2';
CREATE USER 'user3'@'172.30.1.43' IDENTIFIED BY 'user3';
CREATE USER 'user4'@'172.30.1.44' IDENTIFIED BY 'user4';
--CREATE USER 'root'@'%' IDENTIFIED BY 'mysql';


-- =========================================================
-- 계정 단위 IP 제한 없음. 어떤 IP든 접속 가능
-- ========================================================= 
-- -- user1
-- CREATE USER 'user1'@'%' IDENTIFIED BY 'user1';
-- -- user2
-- CREATE USER 'user2'@'%' IDENTIFIED BY 'user2';
-- -- user3
-- CREATE USER 'user3'@'%' IDENTIFIED BY 'user3';
-- -- user4
-- CREATE USER 'user4'@'%' IDENTIFIED BY 'user4';
-- ======================================================
