use std::fs;

fn main() {
    let content = fs::read_to_string("input.txt").unwrap();
    let mut matrix: Vec<Vec<bool>> = vec![vec![]];
    let mut counter = 0;

    for i in 0..content.len() {
        let c = content.chars().nth(i).unwrap();
        let len = matrix.len();

        if c == '#' {
            matrix[len - 1].push(true)
        } else if c == '.' {
            matrix[len - 1].push(false)
        } else if c == '\n' {
            matrix.push(vec![])
        }
    }

    for i in 0..matrix.len() - 1{
        for j in 0..matrix[i].len(){
            let mut x_offset = 1;
            let mut y_offset = 1;
            loop {
                if i + y_offset >= matrix.len() - 1 || j + x_offset >= matrix[i].len() { break; }

                if  matrix[i][j] &&
                    matrix[i + y_offset][j] &&
                    matrix[i + y_offset][j + x_offset] &&
                    matrix[i][j + x_offset] {
                        counter+=1;
                    }

                y_offset += 1;
                x_offset += 1;
            }
        }
    }

    println!("{counter}")
}
