## ============================================
## JOIN : 테이블 조합으로 원하는 데이터 추출 / 선택
##         종류 : 내부 (INNER) / 외부(OUTER)
-- ================================================
-- DB 선택 및 TB 생성
-- ================================================
-- DB 생성 
CREATE DATABASE IF NOT EXISTS sakila;
-- DB 선택
use sakila;


-- ==========================================
-- 데이터 조회
-- ==========================================

-- [내부 조인] : Equi Join : 두개 TB에 기준 컬럼의 값이 동일한 것만 선택
--              customer TB, address TB
--              고객정보에 상세 주소 정보 입력

-- select customer.first_name, customer.last_name, address.address
-- from customer INNER JOIN address
-- on customer.address_id = address.address_id;

select c.first_name, c.last_name, a.address
from customer as c INNER JOIN address as a
on c.address_id = a.address_id;

-- [내부 조인] : Equi Join : 두개 TB에 기준 컬럼의 값이 동일한 것만 선택
--              customer TB => cu, address TB => ad , city => ci TB
--              고객정보에 도시명, 상세 주소 정보 입력

select cu.first_name, cu.last_name, ci.city, ad.address, ad.address2
from customer as cu 
inner join address as ad on cu.address_id = ad.address_id
inner join city as ci on ci.city_id = ad.city_id;