let file_to_bytes filename =
  let ic = open_in_bin filename in
  let len = in_channel_length ic in
  let buf = Bytes.create len in
  really_input ic buf 0 len;
  close_in ic;
  buf

let iter_chunks buf chunk_size f =
  let len = Bytes.length buf in
  let rec loop i =
    if i < len then (
      let n = min chunk_size (len - i) in
      let chunk = Bytes.sub buf i n in
      f i chunk;
      loop (i + n))
  in
  loop 0

let print_offset i = Printf.printf "%08x: " i

let print_byte_cols buf =
  let len = Bytes.length buf in
  for j = 0 to len - 1 do
    Printf.printf "%02x" (Char.code (Bytes.get buf j));
    if (j + 1) mod 2 = 0 then print_char ' '
  done;
  if len mod 16 <> 0 then
    print_string (String.make (((16 - len) * 2) + ((16 / len) - 1)) ' ');
  ()

let print_ascii_bytes buf =
  let is_printable c =
    let code = Char.code c in
    code >= 32 && code < 127
  in
  print_bytes (Bytes.map (fun c -> if is_printable c then c else '.') buf)

let () =
  let buf = file_to_bytes "ocaml.opam" in
  iter_chunks buf 16 (fun i chunk ->
      print_offset i;
      print_byte_cols chunk;
      print_char ' ';
      print_ascii_bytes chunk;
      print_newline ())
