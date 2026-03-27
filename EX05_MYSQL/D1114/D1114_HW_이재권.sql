-- 'sakila' 데이터베이스를 사용합니다.
use sakila;

-- 'customer' 테이블의 구조를 확인합니다.
desc customer;

select * from customer WHERE first_name = 'MARIA';

select * from customer WHERE address_id = 200;

select * from customer WHERE address_id < 'MARIA';

select * from customer WHERE first_name = 'MARIA';

select * from customer WHERE first_name <'MARIA';

select * from payment where payment_date = '2025-07-09 13:24:07';

select * from payment where payment_date < '2025-07-09 13:24:07';

select * from customer where address_id between 5 and 10;

select * from payment where payment_date between '2005-06-17' and '2005-07-19';

select * from payment where payment_date = '2005-07-08 07:33:56';

select * from payment where first_name between 'M' and 'O';

select * from payment where first_name not between 'M' and 'O';
select * from city where city = 'Sunnyvale' and country_id = 103;

select * from payment where payment_date >= '2005-06-01' and payment_date <= '2005-07-05';

select * from customer where first_name = 'MARIA' or first_name = 'LINDA';

select * from customer where first_name = 'MARIA' or first_name = 'LINDA' or first_name = 'NANCY';

select * from customer where first_name IN ('MARIA','LINDA','NANCY');

select * from city where country_id = 86 OR country_id = 103 AND city IN ('Cheju','Sunnyvale','Dallas');

select * from city where country_id = 103;

select * from city where country_id = 86 AND city IN ('Cheju','Sunnyvale','Dallas');

select * from city where (country_id = 86 OR country_id = 103)  AND city IN ('Cheju','Sunnyvale','Dallas');

select * from city where country_id in (103, 86)  AND city IN ('Cheju','Sunnyvale','Dallas');

select * from address;

#select * from address where address2 = NULL;

select * from address where address2 is NULL;

select * from address where address2 is  not NULL;

select * from address where address2 ='';