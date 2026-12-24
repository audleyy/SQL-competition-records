SELECT 'teams', id, 0, xmin::text FROM teams
UNION ALL SELECT 'participants', id, 0, xmin::text FROM participants
UNION ALL SELECT 'tasks', id, 0, xmin::text FROM tasks WHERE competition_id = 1
UNION ALL SELECT 'registrations', team_id, 0, xmin::text FROM registrations WHERE competition_id = 1
UNION ALL SELECT 'solutions', team_id, task_id, xmin::text FROM solutions WHERE competition_id = 1
ORDER BY 1, 2, 3;
