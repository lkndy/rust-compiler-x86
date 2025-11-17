import os
import subprocess
import shutil
import glob

# Archivos c++
programa = ["main.cpp", "scanner.cpp", "token.cpp", "parser.cpp", "ast.cpp", "visitor.cpp"]

# Compilar con flags necesarios
compile = ["g++", "-std=c++17", "-o", "compiler"] + programa
print("Compilando:", " ".join(compile))
result = subprocess.run(compile, capture_output=True, text=True)

if result.returncode != 0:
    print("Error en compilación:\n", result.stderr)
    exit(1)

print("Compilación exitosa\n")

# Ejecutar
input_dir = "inputs"
output_dir = "outputs"
os.makedirs(output_dir, exist_ok=True)

# Ejecutar todos los archivos input*.txt (1-14)
print("=" * 60)
print("Ejecutando tests input*.txt")
print("=" * 60)
for i in range(1, 15):
    filename = f"input{i}.txt"
    filepath = os.path.join(input_dir, filename)

    if os.path.isfile(filepath):
        print(f"\nEjecutando {filename}...", end=" ")
        run_cmd = ["./compiler", filepath]
        result = subprocess.run(run_cmd, capture_output=True, text=True)

        if result.returncode != 0:
            print(f"ERROR:\n{result.stderr}")
        else:
            print("OK")
        
        # Archivos generados se crean en inputs/ con el mismo nombre base
        base_name = filename.replace(".txt", "")
        generated_file = os.path.join(input_dir, f"{base_name}.s")
        
        # Mover archivo generado si existe
        if os.path.isfile(generated_file):
            dest_file = os.path.join(output_dir, f"{base_name}.s")
            shutil.move(generated_file, dest_file)
    else:
        print(f"{filename} no encontrado en {input_dir}")

# Ejecutar todos los archivos test_*.txt
print("\n" + "=" * 60)
print("Ejecutando tests de extensiones test_*.txt")
print("=" * 60)

test_files = sorted(glob.glob(os.path.join(input_dir, "test_*.txt")))
for filepath in test_files:
    filename = os.path.basename(filepath)
    print(f"\nEjecutando {filename}...", end=" ")
    run_cmd = ["./compiler", filepath]
    result = subprocess.run(run_cmd, capture_output=True, text=True)

    if result.returncode != 0:
        print(f"ERROR:\n{result.stderr}")
    else:
        print("OK")
    
    # Archivos generados
    base_name = filename.replace(".txt", "")
    generated_file = os.path.join(input_dir, f"{base_name}.s")
    
    # Mover archivo generado si existe
    if os.path.isfile(generated_file):
        dest_file = os.path.join(output_dir, f"{base_name}.s")
        shutil.move(generated_file, dest_file)

print("\n" + "=" * 60)
print("Todos los tests completados")
print("=" * 60)
