-- Лабораторная работа 7. Базы данных

DELIMITER //
CREATE PROCEDURE GetEmployeesByExperience(IN min_exp INT)
BEGIN
    SELECT ФИО, Стаж, ЗП 
    FROM Table_Тагиров 
    WHERE Стаж >= min_exp;
END; //
DELIMITER ;


DROP PROCEDURE IF EXISTS AddBonus;

DROP PROCEDURE IF EXISTS AddBonus;

DELIMITER //
CREATE PROCEDURE AddBonus(IN emp_id INT, IN bonus_amount DECIMAL(10,2))
BEGIN
    UPDATE Table_Тагиров 
    SET ЗП = ЗП + bonus_amount 
    WHERE id = emp_id;
    
    SELECT 
        id AS ID,
        ФИО, 
        (ЗП - bonus_amount) AS ЗП_До, 
        bonus_amount AS Премия, 
        ЗП AS ЗП_После
    FROM Table_Тагиров 
    WHERE id = emp_id;
END; //
DELIMITER ;



