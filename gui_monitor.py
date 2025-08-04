import subprocess
import threading
import tkinter as tk
from tkinter import scrolledtext

class CongestionMonitorGUI:
    def __init__(self, root):
        self.root = root
        self.root.title("Network Congestion Monitor")
        self.root.geometry("700x400")

        self.output_text = scrolledtext.ScrolledText(root, wrap=tk.WORD, font=("Courier", 10))
        self.output_text.pack(expand=True, fill='both')

        self.run_congestion_monitor()

    def run_congestion_monitor(self):
        def read_output():
            # Start the C++ executable
            process = subprocess.Popen(
                ["congestion.exe"],
                stdout=subprocess.PIPE,
                stderr=subprocess.STDOUT,
                text=True,
                bufsize=1
            )

            # Read and insert line-by-line
            for line in process.stdout:
                self.output_text.insert(tk.END, line)
                self.output_text.see(tk.END)  # Scroll to bottom

            process.stdout.close()
            process.wait()

        thread = threading.Thread(target=read_output, daemon=True)
        thread.start()

if __name__ == "__main__":
    root = tk.Tk()
    app = CongestionMonitorGUI(root)
    root.mainloop()
