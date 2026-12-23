SELECT teams.name,
       COUNT(solutions.task_id) AS solved,
       COALESCE(SUM(tasks.points), 0) AS score,
       MAX(solutions.solved_at) AS last_solution
FROM registrations
JOIN teams ON registrations.team_id = teams.id
LEFT JOIN solutions
  ON registrations.team_id = solutions.team_id
  AND registrations.competition_id = solutions.competition_id
LEFT JOIN tasks ON solutions.task_id = tasks.id
WHERE registrations.competition_id = :competition
GROUP BY teams.id
ORDER BY score DESC, last_solution ASC, teams.name;
