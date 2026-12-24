INSERT INTO tasks (competition_id, name, category, points)
VALUES (1, :name, :category, :points) RETURNING id;
