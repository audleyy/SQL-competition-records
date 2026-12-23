SELECT teams.name, COUNT(*) AS solved
FROM teams
JOIN solutions ON teams.id = solutions.team_id
WHERE solutions.competition_id = :competition
GROUP BY teams.id
HAVING COUNT(*) >= :amount
ORDER BY solved DESC;
