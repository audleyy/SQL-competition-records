SELECT tasks.id, tasks.name, tasks.category,
       tasks.points, COUNT(solutions.team_id) AS solved
FROM tasks
LEFT JOIN solutions ON tasks.id = solutions.task_id
WHERE tasks.competition_id = :competition
GROUP BY tasks.id
ORDER BY tasks.points;
