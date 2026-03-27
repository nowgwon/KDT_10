## ===========================================
## SELECT 용법
## ===========================================
## - ① 테이블에서 데이터 조회    
## - ② 단순 계산 결과 출력
## - ③ 날짜/문자열/수학 등 함수 결과 확인용 
## - ④ 시스템/환경 정보 확인용
## - ⑤ 변수에 값을 넣거나, 변수값을 확인할 때
## ===========================================
## - ① 테이블에서 데이터 조회
##     from DB_NAME.Table
SELECT countrycode from world.city;
sel
select countrycode from world.city;

## - ② 단순 계산 결과 출력
SELECT 5+2, 5-2, 5*2, 5/2, 5 % 2;
select 5+2, 5-2, 5*2, 5/2, 5 % 2;

## - 별칭 지정 : 컬럼명을 다른 이름으로 지정 
SELECT 5+2 AS 'ADD', 5*2 ;


## - ③ 날짜/문자열/수학 등 함수 결과 확인용 
SELECT now(); 

SELECT CONCAT('Hello', ' ', 'MySQL'), LENGTH("한글");

select concat('hello', '', 'MYSQL'), LENGTH('한글');



## - ④ 시스템/환경 정보 확인용
SELECT VERSION();      -- MySQL 버전
SELECT DATABASE();     -- 현재 사용 중인 DB
SELECT USER();         -- 현재 접속 사용자


## - ⑤ 변수에 값을 넣거나, 변수값을 확인할 때
##    @변수명 := 값 [권장]   @변수명 = 값 [비교연산자와 혼동]
SELECT @x := 10, @y := 20, @z = 9;
SELECT @x + @y as sum;

select @x := 10, @y :=20, @z=9;
select @x + @y as sum;

select @x :=10, @y :=20, @z=9;
select @x + @y as sum;

SELECT 'AB' +3, 'AB' -3 ,'AB'*3;

select 'AB' + 3, 'AB'-3, 'AB'*3;

SELECT  '1' +3,  '1' -3 , '1'*3,  '5'/'2',  '5' div 2 ,  '5' % 3,  '5' mod '3' ;

SELECT '1'+3, '1'-3, '1' *3, '5'/'2'