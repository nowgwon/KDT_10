/* ＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝
   내장　데이터베이스　활용　－　데이터　조회
   ＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝
   (이 부분은 주석이라 전각 문자가 있어도 큰 문제는 없습니다.)
*/


-- 'sakila' 데이터베이스를 사용합니다.
use sakila;

-- 'customer' 테이블의 구조를 확인합니다.
desc customer;


-- ［１］간단한　데이터　조회　＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝
-- 고객의　ｆｉｒｓｔ＿ｎａｍｅ만　조회
select first_name from customer;

-- 고객의　ｆｉｒｓｔ＿ｎａｍｅ，ｌａｓｔ＿ｎａｍｅ　조회
select first_name, last_name from customer;

-- ［２］조건　만족하는　데이터　조회　＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝
-- 　ｗｈｅｒｅ　조건　；
-- 　조건　：　컬럼명　연산자　조건
-- 　＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝
-- ｆｉｒｓｔ　ｎａｍｅ　＇ＭＡＲＩＡ＇인　고객　정보　４개　출력
select first_name, customer_id, active, create_date
from customer
where first_name = 'MARIA';

-- customer_id가　９인　고객　정보　４개　출력

select customer_id, first_name, last_name, active
from customer
where customer_id = '9';

-- [실1] 현재 활동 중인 고객 정보만 추출 
select customer_id, first_name, last_name, active
from customer
where active = '1';

-- [실2] 이메일이 없는 고객 정보만 추출

select customer_id, first_name, last_name, active, email
from customer
where email is null;

-- [실3] 고객 아이디가 짝수인 확률

select customer_id, first_name, last_name, active, email
from customer
where customer_id % '2'='0';