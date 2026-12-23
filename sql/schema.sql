CREATE TABLE competitions (
  id SERIAL PRIMARY KEY,
  name VARCHAR(100) NOT NULL,
  date DATE NOT NULL
);

CREATE TABLE teams (
  id SERIAL PRIMARY KEY,
  name VARCHAR(100) NOT NULL UNIQUE,
  organization VARCHAR(100) NOT NULL
);

CREATE TABLE participants (
  id SERIAL PRIMARY KEY,
  team_id INTEGER NOT NULL REFERENCES teams(id),
  nickname VARCHAR(50) NOT NULL UNIQUE
);

CREATE TABLE tasks (
  id SERIAL PRIMARY KEY,
  competition_id INTEGER NOT NULL REFERENCES competitions(id),
  name VARCHAR(100) NOT NULL,
  category VARCHAR(50) NOT NULL,
  points INTEGER NOT NULL CHECK (points > 0),
  UNIQUE (competition_id, name),
  UNIQUE (competition_id, id)
);

CREATE TABLE registrations (
  competition_id INTEGER REFERENCES competitions(id),
  team_id INTEGER REFERENCES teams(id),
  PRIMARY KEY (competition_id, team_id)
);

CREATE TABLE solutions (
  competition_id INTEGER NOT NULL,
  team_id INTEGER NOT NULL,
  task_id INTEGER NOT NULL,
  solved_at TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP,

  PRIMARY KEY (team_id, task_id),

  FOREIGN KEY (competition_id, team_id)
    REFERENCES registrations(competition_id, team_id),

  FOREIGN KEY (competition_id, task_id)
    REFERENCES tasks(competition_id, id)
);
