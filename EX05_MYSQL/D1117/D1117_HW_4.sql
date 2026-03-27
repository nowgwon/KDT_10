--===============
--4장
--=================
use world

SELECT * FROM country WHERE Code = 'KOR';

SELECT * FROM country WHERE Region LIKE '%Asia%';

SELECT * FROM country WHERE name LIKE '_____';

SELECT * FROM country ORDER BY Population DESC;

SELECT * FROM country WHERE LifeExpectancy <= 70 AND LifeExpectancy >= 60

SELECT * FROM country WHERE LifeExpectancy BETWEEN 60 AND 70;

SELECT * FROM country
WHERE name LIKE '%g%' OR name LIKE '%u%'
ORDER BY Population DESC;

SELECT Region, count(*) AS cnt FROM country
GROUP BY Region ORDER BY cnt DESC;
--======================================


--===============
--5장
--=================