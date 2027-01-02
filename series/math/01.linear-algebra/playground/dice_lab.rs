use std::{
    env,
    process::ExitCode,
    time::{SystemTime, UNIX_EPOCH},
};

fn next_random(state: &mut u64) -> u64 {
    let mut x = *state;
    x ^= x << 13;
    x ^= x >> 7;
    x ^= x << 17;
    *state = x;
    x
}

fn positive_number<T>(arg: Option<String>, name: &str) -> Result<T, String>
where
    T: std::str::FromStr + PartialOrd + From<u8>,
{
    arg.and_then(|s| s.parse::<T>().ok())
        .filter(|n| *n > T::from(0))
        .ok_or_else(|| format!("{name}必须是有效的正整数"))
}

fn run() -> Result<(), String> {
    let mut args = env::args().skip(1);
    let sides: usize = positive_number(args.next(), "面数")?;
    let rolls: u64 = positive_number(args.next(), "次数")?;

    if args.next().is_some() {
        return Err("只接受两个参数".into());
    }

    let mut counts = Vec::new();
    counts.try_reserve_exact(sides).map_err(|_| "面数太大，无法分配内存")?;
    counts.resize(sides, 0_u64);

    let mut state = SystemTime::now()
        .duration_since(UNIX_EPOCH)
        .map_or(1, |d| d.as_nanos() as u64)
        .max(1);

    let n = sides as u64;
    let limit = u64::MAX - u64::MAX % n;

    for _ in 0..rolls {
        loop {
            let value = next_random(&mut state);
            if value <= limit {
                counts[(value % n) as usize] += 1;
                break;
            }
        }
    }

    let theoretical = 100.0 / sides as f64;

    println!("  面 |     次数 |   实际% |   理论% | 偏差(百分点)");
    println!("-----+----------+---------+---------+------------");

    for (i, &count) in counts.iter().enumerate() {
        let actual = 100.0 * count as f64 / rolls as f64;
        let deviation = actual - theoretical;
        println!(
            "{:>4} | {:>8} | {:>7.2} | {:>7.2} | {:>+11.2}",
            i + 1, count, actual, theoretical, deviation
        );
    }

    Ok(())
}

fn main() -> ExitCode {
    if let Err(message) = run() {
        eprintln!("{message}");
        eprintln!("用法：./dice_lab <面数> <次数>");
        return ExitCode::FAILURE;
    }
    ExitCode::SUCCESS
}