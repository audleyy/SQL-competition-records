SELECT tasks.name AS task_name, tasks.category,
       COUNT(solutions.team_id) AS teams_solved
FROM tasks
LEFT JOIN solutions ON tasks.id = solutions.task_id
WHERE tasks.competition_id = 1
GROUP BY tasks.name, tasks.category
HAVING COUNT(solutions.team_id) < (
  SELECT COUNT(*) / 2.0
  FROM registrations
  WHERE competition_id = 1
)
ORDER BY COUNT(solutions.team_id), tasks.name;
