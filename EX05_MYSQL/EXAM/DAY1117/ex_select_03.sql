-- ===========================================================
-- 1. GROUP BY 문제
-- ===========================================================

use employees;

desc employees;
-- ----------------------------------------------------------
-- G1. 성별별 직원 수
-- 테이블: employees.employees
-- ----------------------------------------------------------
select gender='M' as 여자, count(*)
from employees
group by gender;


-- ----------------------------------------------------------
-- G2. 부서별 현재 직원 수
-- 테이블: employees.employees
-- ----------------------------------------------------------
select count(distinct emp_no)
from titles,departments
where to_date > now();


-- ----------------------------------------------------------
-- G3.직급별 직원 수 (전체 이력 기준)
-- 테이블: employees.title
-- ----------------------------------------------------------
select dept_name as'직급별 직원 수 (전체 이력 기준)',count( *) as'직급별 직원 수 (전체 이력 기준)'
from departments,employees
group by dept_no, dept_name;




-- select count(dept_no='d002')
--  from departments,employees;
--  select count(dept_no='d002')
--  from departments;
--  select count(dept_no='d003')
--  from departments;
--  select count(dept_no='d004')
--  from departments;
--  select count(dept_no='d005')
--  from departments;
--  select count(dept_no='d006')
--  from departments;
--  
--  select count(dept_no='d007')
--  from departments;
--  select count(dept_no='d008')
--  from departments;
--  select count(dept_no='d009')
--  from departments;
--  

-- ----------------------------------------------------------
-- G4. 직급별 “현재” 직원 수
-- 테이블: employees.title
-- ----------------------------------------------------------
select count(*)
from titles
where to_date > now();


-- ----------------------------------------------------------
-- G5.부서별 평균 급여 (현재 기준)
-- 테이블: employees.title
-- ----------------------------------------------------------
select dept_no, salary## avg ?
from departments, salaries
group by dept_no, salary;


-- ----------------------------------------------------------
-- G6.입사 연도별 직원 수
-- 테이블: employees.employees
-- ----------------------------------------------------------
select from_date as 연도, count(*)
from departments, titles
group by from_date;



-- ----------------------------------------------------------
-- G7.부서별 남녀 인원수
-- 테이블: employees.employees
-- ----------------------------------------------------------
select dept_name, count(*)
from departments, employees
group by dept_name, gender='M', gender='F';



-- ----------------------------------------------------------
-- G8.부서별 평균 재직 일수
-- 테이블: employees.employees
-- ----------------------------------------------------------
select *
from dept_emp;



-- ----------------------------------------------------------
-- G9.직급별 평균 급여 (현재 직급 + 현재 급여)
-- 테이블: employees.employees
-- ----------------------------------------------------------
select dept_name, salary ## avg ?
from departments, salaries
group by dept_name, salary;



-- ----------------------------------------------------------
-- G10.부서별 직원 수 + 전체 합계 
-- 테이블: employees.employees
-- ----------------------------------------------------------
select *
from departments, employees;

select emp_no
from departments, employees
group by dept_name, d