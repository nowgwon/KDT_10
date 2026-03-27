-- Active: 1763095411424@@127.0.0.1@3306@sakila
-- ==========================================================
-- JOIN : 테이블 조합으로 원하는 데이터 추출/선택
--       종류: 내부(INNER) / 외부(OUTER)
-- ==========================================================
-- DB 선택 및 TB 생성
-- ==========================================================
-- DB 선택
use sakila;

-- ==========================================================
-- 데이터 조회
-- ==========================================================

-- [외부 조인 ] Equi Join : 두개 TB에 기준 컬럼의 값이 동일한 것만 선택
--             store TB, address TB
--             주소와 관련된 상점 정보 추출
-- SELECT a.first_name, s.store_id
-- FROM customer as a LEFT OUTER JOIN store as s 
-- ON a.store_id = s.store_id;

-- [내부 조인 ] Equi Join : 두개 TB에 기준 컬럼의 값이 동일한 것만 선택
--             customer TB -> cu, address TB-> ad, city TB-> ci
--              고객정보에 도시명, 상세주소 정보 선택

-- full outer join : mysql 제공 x, left outer join + right outer join
SELECT a.address, s.store_id
FROM address as a LEFT OUTER JOIN store as s 
ON a.address_id = s.address_id
where s.address_id is null
UNION
SELECT a.address, s.store_id
FROM address as a RIGHT OUTER JOIN store as s 
ON a.address_id = s.address_id
where s.address_id is null;



