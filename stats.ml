(* OCaml Statistics Calculator - Functional Paradigm *)

(* Calculate mean using fold *)
let calculate_mean lst =
  let n = List.length lst in
  let sum = List.fold_left ( + ) 0 lst in
  float_of_int sum /. float_of_int n

(* Calculate median on a sorted list *)
let calculate_median lst =
  let sorted = List.sort compare lst in
  let n = List.length sorted in
  let get_nth i = List.nth sorted i in
  if n mod 2 = 1 then
    float_of_int (get_nth (n / 2))
  else
    (float_of_int (get_nth (n / 2 - 1)) +. float_of_int (get_nth (n / 2))) /. 2.0

(* Build a frequency map using fold *)
let build_freq_map lst =
  List.fold_left (fun map x ->
    let count = try List.assoc x map with Not_found -> 0 in
    (x, count + 1) :: (List.remove_assoc x map)
  ) [] lst

(* Calculate mode: find max frequency, then collect all with that frequency *)
let calculate_mode lst =
  let freq_map = build_freq_map lst in
  let max_freq = List.fold_left (fun acc (_, c) -> max acc c) 0 freq_map in
  List.filter_map (fun (v, c) -> if c = max_freq then Some (v, c) else None) freq_map

(* Pretty-print a list of integers *)
let print_list lst =
  print_string "[";
  List.iteri (fun i x ->
    if i > 0 then print_string ", ";
    print_int x
  ) lst;
  print_string "]"

let () =
  let data = [4; 1; 2; 2; 3; 5; 3; 3; 7; 8; 1] in

  print_endline "=== OCaml Statistics Calculator (Functional) ===";
  print_string "Data: ";
  print_list data;
  print_newline ();
  print_newline ();

  Printf.printf "Mean:   %.2f\n" (calculate_mean data);
  Printf.printf "Median: %.2f\n" (calculate_median data);

  let modes = calculate_mode data in
  let sorted_modes = List.sort (fun (a, _) (b, _) -> compare a b) modes in
  print_string "Mode(s): ";
  List.iteri (fun i (v, c) ->
    if i > 0 then print_string ", ";
    Printf.printf "%d (freq: %d)" v c
  ) sorted_modes;
  print_newline ()