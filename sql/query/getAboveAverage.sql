SELECT teams.name AS team_name, SUM(tasks.points) AS score
FROM solutions
JOIN teams ON teams.id = solutions.team_id
JOIN tasks ON tasks.id = solutions.task_id
WHERE solutions.competition_id = 1
GROUP BY teams.name
HAVING SUM(tasks.points) > (
  SELECT AVG(scores.total)
  FROM (
    SELECT COALESCE(SUM(tasks.points), 0) AS total
    FROM registrations
    LEFT JOIN solutions ON solutions.team_id = registrations.team_id
                       AND solutions.competition_id = registrations.competition_id
    LEFT JOIN tasks ON tasks.id = solutions.task_id
    WHERE registrations.competition_id = 1
    GROUP BY registrations.team_id
  ) AS scores
)
ORDER BY SUM(tasks.points) DESC, teams.name;
