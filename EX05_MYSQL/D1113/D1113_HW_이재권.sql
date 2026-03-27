DROP DATABASE IF EXISTS s_db;

CREATE DATABASE s_db;

/* 2. 생성한 DB 사용 */
USE s_db;

/* (파일 기준 4개 컬럼) */
CREATE TABLE life_satis (
    region_name VARCHAR(50),
    data_year INT,
    score INT,
    ranking INT
);

/* 4. Insert 5개 */
INSERT INTO life_satis (region_name, data_year, score, ranking)
VALUES
('서울', 2023, 75, 3),
('부산', 2023, 72, 5),
('제주', 2023, 80, 1),
('대구', 2023, 78, 2),
('광주', 2023, 74, 4);

SELECT * FROM life_satisfaction;