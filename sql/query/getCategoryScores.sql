SELECT teams.name AS team_name, tasks.category,
       COUNT(*) AS solved, SUM(tasks.points) AS score
FROM solutions
JOIN teams ON teams.id = solutions.team_id
JOIN tasks ON tasks.id = solutions.task_id
WHERE solutions.competition_id = 1
GROUP BY teams.name, tasks.category
ORDER BY teams.name, SUM(tasks.points) DESC, tasks.category;
