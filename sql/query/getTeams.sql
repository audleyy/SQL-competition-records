SELECT teams.id, teams.name, teams.organization,
       COUNT(participants.id) AS members
FROM teams
JOIN registrations ON teams.id = registrations.team_id
LEFT JOIN participants ON teams.id = participants.team_id
WHERE registrations.competition_id = :competition
GROUP BY teams.id
ORDER BY teams.name;
