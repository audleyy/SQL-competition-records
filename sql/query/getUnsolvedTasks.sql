SELECT id, name, category, points
FROM tasks
WHERE competition_id = :competition
AND NOT EXISTS (
  SELECT 1
  FROM solutions
  WHERE solutions.task_id = tasks.id
  AND solutions.team_id = :team
)
ORDER BY points;
