use std::fs::File;
use std::io::{BufRead, BufReader};
use std::process;

const EPS: f64 = 1e-9;

fn comp_float(x: f64, y: f64) -> bool {
    let del = (x - y).abs();
    del <= EPS || del <= EPS * x.abs().max(y.abs())
}

fn get_numbers(path: &str) -> Vec<f64> {
    let file = File::open(path).unwrap_or_else(|_| {
        eprintln!("Error: Could not open {}", path);
        process::exit(1);
    });

    let reader = BufReader::new(file);
    let mut numbers = Vec::new();

    for line in reader.lines() {
        if let Ok(l) = line {
            for word in l.split_whitespace() {
                if let Ok(num) = word.parse::<f64>() {
                    numbers.push(num);
                }
            }
        }
    }
    numbers
}

fn main() {
    let ans_nums = get_numbers("ans.txt");
    let out_nums = get_numbers("output.txt");

    if ans_nums.len() != out_nums.len() {
        println!("WA: File size mismatch ({} vs {})", ans_nums.len(), out_nums.len());
        process::exit(1);
    }

    for (i, (a, o)) in ans_nums.iter().zip(out_nums.iter()).enumerate() {
        if !comp_float(*a, *o) {
            println!("WA: Difference at index {}. Expected {}, found {}", i, a, o);
            process::exit(1);
        }
    }

    println!("Accepted");
}