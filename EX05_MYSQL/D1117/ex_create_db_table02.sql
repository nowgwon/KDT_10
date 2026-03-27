-- ======================================================
-- 실습용 DB : DOItsql
--       TB : doit_tb 
-- ======================================================
DROP DATABASE IF EXISTS doitsql;

-- DB 생성 
CREATE DATABASE IF NOT EXISTS doitsql;

-- DB 선택
USE doitsql;

-- TB 생성
CREATE TABLE IF NOT EXISTS doit_tb
(
    col_1 int PRIMARY KEY AUTO_INCREMENT,
    col_2 VARCHAR(50),
    col_3 int    
);
-- TB 생성
CREATE TABLE IF NOT EXISTS data_tb
(
    col_2 VARCHAR(50),
    col_3 int,   
    col_4 char(2)
);

-- DB내에 TB 확인

SHOW TABLES;

-- DB내에 TB 확인
desc doit_tb;

-- 데이터 추가 
INSERT INTO data_tb VALUES 
('TEST',  10, 'G'),('Thi',  10, 'T'),('TEguST',  10, 'T'),('TEST',  10, 'T'),('TEST',  9, 'T'),
('ang',  10, 'V'),('TEST',  5, 'B'),('TaT',  8, 'C'),('he',  5, 'E'),('hi',  3, 'T'),
('TEST',  4, 'T'),('TbT',  10, 'T'),('TEST',  10, 'T'),('hi',  6, 'T'),('ho',  10, 'T');

-- 데이터 추가 
INSERT INTO doit_tb VALUES 
(1,  'TEST', 10);


-- AUTO_INCREMENT 자동증가 
INSERT INTO doit_tb (col_2,col_3) 
VALUES ('OK', 100); 

INSERT INTO doit_tb (col_2,col_3) 
VALUES ('OK', 100),
       ('YES', 90),
       ('Good', 1); 

-- AE 컬럼도 값 지정 
INSERT INTO doit_tb VALUES 
(8,  'TEST', 10);
-- ====================================
-- select -> insert 
-- data_tb ==> doti_tb로 데이터 추가
-- ====================================
INSERT into doit_tb(col_2,col_3)
select col_2, col_3 from data_tb;

-- ====================================
-- select 결과 -> create  
-- ====================================
CREATE Table CopyTB AS (select * from data_tb);

-- 전체 데이터 조회
select * from doit_tb;


-- AE 설정값 변경
set @@AUTO_INCREMENT_increment = 5;

-- 현재 마지막 AE 값 확인
select LAST_INSERT_ID() '마지막 AE 번호';