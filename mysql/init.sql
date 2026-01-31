USE testdb;

-- Create a sample table
CREATE TABLE IF NOT EXISTS test_table (
    id INT PRIMARY KEY AUTO_INCREMENT,
    name VARCHAR(50)
);

-- Insert some test data
INSERT INTO test_table (name) VALUES 
    ('Alice'),
    ('Bob'),
    ('Charlie');