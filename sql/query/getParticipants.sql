SELECT nickname
FROM participants
WHERE team_id = :team
ORDER BY nickname;
