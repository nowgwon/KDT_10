## ============================================
## JOIN : 테이블 조합으로 원하는 데이터 추출 / 선택
##         종류 : 내부 (INNER) / 외부(OUTER)
-- ================================================
-- DB 선택 및 TB 생성
-- ================================================

DROP DATABASE IF EXISTS mydb;

-- DB 생성 
CREATE DATABASE IF NOT EXISTS mydb;
-- DB 선택
use mydb;

-- TB 생성
create table A( id int primary key, ename char(3) not null,
mgr char(3) not null);

create table B( id int primary key, kname char(3) not null);

insert into A VALUES(1, 'AAA', 'TOP'), (2, 'BBB', 'AAA'), (3, 'CCC', 'BBB'), 
(11, '111', 'TOP'), (22, '222', '111'), (33, '333', '111');

insert into B 
VALUES(1, '가' ), (2, '나' ), (3, '다' ), (4, '라' ), (5, '마마마' ), (6, '바바바' );

select * from A;
select * from B;
select A.ID, A.ENAME, B.KNAME
from A inner join B
ON A.ID = B.ID;

select A.ID, A.ENAME, B.KNAME
from A inner join B
ON A.ID > 22;