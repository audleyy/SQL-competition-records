SELECT teams.name AS team_name, MIN(solutions.solved_at) AS first_solution,
       MAX(solutions.solved_at) AS last_solution,
       MAX(solutions.solved_at) - MIN(solutions.solved_at) AS solution_interval
FROM teams
JOIN solutions ON teams.id = solutions.team_id
WHERE solutions.competition_id = 1
GROUP BY teams.name
HAVING COUNT(*) >= 2
ORDER BY solution_interval DESC, teams.name;
