SELECT teams.id, tasks.id, teams.name, tasks.name,
       tasks.points, solutions.solved_at
FROM solutions
JOIN teams ON solutions.team_id = teams.id
JOIN tasks ON solutions.task_id = tasks.id
WHERE solutions.competition_id = :competition
ORDER BY solutions.solved_at DESC;
