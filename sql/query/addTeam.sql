INSERT INTO teams (name, organization)
VALUES (:name, :organization)
RETURNING id;
