SELECT tasks.name AS task_name, teams.name AS team_name,
       solutions.solved_at
FROM solutions
JOIN tasks ON tasks.id = solutions.task_id
JOIN teams ON teams.id = solutions.team_id
WHERE solutions.competition_id = 1
  AND solutions.solved_at = (
    SELECT MIN(solved_at)
    FROM solutions
    WHERE task_id = tasks.id
  )
ORDER BY solutions.solved_at, tasks.name, teams.name;
