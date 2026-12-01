// Лабораторная работа 7. Базы данных
<?php
$password = trim(file_get_contents('/srv/http/password.txt'));

$link = mysqli_connect("localhost", "root", $password, "Тагиров");
if (!$link) { die("Ошибка подключения: " . mysqli_connect_error()); }
$result = "";

// Если нажата кнопка "Найти по стажу"
if (isset($_POST['search_exp'])) {
    $min_exp = (int)$_POST['min_exp'];
    $res = mysqli_query($link, "CALL GetEmployeesByExperience($min_exp)");
    
    $result = "<h3>Сотрудники со стажем >= $min_exp лет</h3>";
    $result .= "<table border='1' cellpadding='5'><tr><th>ФИО</th><th>Стаж</th><th>ЗП</th></tr>";
    while ($row = mysqli_fetch_assoc($res)) {
        $result .= "<tr><td>{$row['ФИО']}</td><td>{$row['Стаж']}</td><td>{$row['ЗП']}</td></tr>";
    }
    $result .= "</table>";
}

if (isset($_POST['add_bonus'])) {
    $emp_id = (int)$_POST['emp_id'];
    $bonus = (float)$_POST['bonus'];
    $res = mysqli_query($link, "CALL AddBonus($emp_id, $bonus)");
    
    if ($res) {
        $row = mysqli_fetch_assoc($res);
        $result = "<h3>Премия успешно начислена!</h3>";
        $result .= "<p>Сотруднику с ID $emp_id начислено $bonus руб.</p>";
        
        // Выводим таблицу с ID и тремя колонками ЗП
        $result .= "<table border='1' cellpadding='5'>";
        $result .= "<tr><th>ID</th><th>ФИО</th><th>Было (ЗП)</th><th>Премия</th><th>Стало (ЗП)</th></tr>";
        $result .= "<tr>";
        $result .= "<td>{$row['ID']}</td>";
        $result .= "<td>{$row['ФИО']}</td>";
        $result .= "<td>{$row['ЗП_До']}</td>";
        $result .= "<td>{$row['Премия']}</td>";
        $result .= "<td>{$row['ЗП_После']}</td>";
        $result .= "</tr></table>";
    } else {
        $result = "<p style='color:red;'>Ошибка: " . mysqli_error($link) . "</p>";
    }
}

mysqli_close($link);
?>

<!DOCTYPE html>
<html lang="ru">
<head>
    <meta charset="UTF-8">
    <title>Лабораторная работа №7: Хранимые процедуры</title>
    <style>
        body { font-family: Arial, sans-serif; background: #f4f4f9; padding: 20px; }
        .container { max-width: 800px; margin: 0 auto; background: #fff; padding: 20px; border-radius: 10px; box-shadow: 0 0 10px rgba(0,0,0,0.1); }
        h1 { text-align: center; }
        .block { border: 1px solid #ccc; padding: 15px; margin-bottom: 15px; border-radius: 5px; }
        input[type="number"] { padding: 5px; margin-right: 10px; }
        button { padding: 6px 15px; background: #3498db; color: white; border: none; border-radius: 3px; cursor: pointer; }
        button:hover { background: #2980b9; }
        .result { border: 1px solid #ddd; padding: 15px; margin-top: 15px; border-radius: 5px; }
        table { border-collapse: collapse; width: 100%; margin-top: 10px; }
        th, td { border: 1px solid #ccc; padding: 8px; text-align: left; }
        th { background: #eee; }
    </style>
</head>
<body>
    <div class="container">
        <h1>Лабораторная работа №7</h1>
        
        <div class="block">
            <h3>Процедура 1: Поиск по стажу</h3>
            <form method="POST">
                <input type="number" name="min_exp" placeholder="Мин. стаж (лет)" required>
                <button type="submit" name="search_exp">Найти сотрудников</button>
            </form>
        </div>

        <div class="block">
            <h3>Процедура 2: Начисление премии</h3>
            <form method="POST">
                <input type="number" name="emp_id" placeholder="ID сотрудника" required>
                <input type="number" name="bonus" placeholder="Сумма премии" required>
                <button type="submit" name="add_bonus">Начислить</button>
            </form>
        </div>

        <?php if (!empty($result)): ?>
            <div class="result">
                <?php echo $result; ?>
            </div>
        <?php endif; ?>
    </div>
</body>
</html>
