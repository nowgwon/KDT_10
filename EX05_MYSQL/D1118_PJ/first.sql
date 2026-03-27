use projectdb10;

CREATE TABLE ISSUE_TRACKER (
    id               INT AUTO_INCREMENT PRIMARY KEY,
    test_name        VARCHAR(50),
    board_name       VARCHAR(50),
    firmware_version VARCHAR(50),
    tester           VARCHAR(50),
    assignee         VARCHAR(50),
    priority         ENUM('High','Medium','Low','Critical'),
    status           ENUM('접수','완료','진행중'),
    created_at       DATE,
    resolved_at      DATE DEFAULT NULL,
    result           ENUM('PASS','FAIL'),
    memo             VARCHAR(255)
);
DELETE FROM ISSUE_TRACKER;
ALTER TABLE ISSUE_TRACKER AUTO_INCREMENT = 1;

INSERT INTO ISSUE_TRACKER (id, test_name, board_name, firmware_version, tester, category, priority, status, created_at, resolved_at) VALUES
.75V (설정값: 2.7V) → 배터리 과방전 위험', '최품질', '강개발(SW)', 'BMS_메인', 'Critical', '접수', '2025-11-18 12:20:00', NULL)';

SELECT 
priority AS 중요도,
COUNT(*) AS 해결_건수,
ROUND(AVG(TIMESTAMPDIFF(HOUR, created_at, resolved_at)), 1) AS MTTR_시간
FROM 
    ISSUE_TRACKER
WHERE 
    status = '완료'
GROUP BY 
    priority
ORDER BY 
    MTTR_시간 ASC; -- 시간이 짧은 순(빨리 해결한 순)으로 정렬

SELECT id, test_name, priority, status, memo 
FROM ISSUE_TRACKER
WHERE status IN ('접수', '진행중')
ORDER BY created_at DESC;

SELECT id, test_name, board_name, tester
FROM ISSUE_TRACKER
WHERE priority = 'Critical' AND status != '완료';

SELECT 
    board_name AS 보드명, 
    COUNT(*) AS 전체_이슈_수,
    COUNT(CASE WHEN status = '완료' THEN 1 END) AS 해결된_수,
    COUNT(CASE WHEN status != '완료' THEN 1 END) AS 남은_수
FROM ISSUE_TRACKER
GROUP BY board_name;