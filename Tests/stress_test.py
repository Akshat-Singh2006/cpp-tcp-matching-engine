import socket
import threading
import random
import time

def simulate_client(client_id):
    try:
        # Create a TCP socket
        s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        s.connect(('127.0.0.1', 8080))
        
        for _ in range(20): # Each client sends 20 rapid-fire orders
            order_type = random.choice(["BUY", "SELL"])
            price = round(random.uniform(99.0, 101.0), 2)
            qty = random.randint(1, 100)
            
            payload = f"{client_id} {order_type} {price} {qty}\n"
            s.sendall(payload.encode())
            
            # Tiny sleep to mimic network jitter
            time.sleep(random.uniform(0.01, 0.05))
            
        s.close()
    except Exception as e:
        print(f"Client {client_id} failed: {e}")

print("Launching Swarm...")
start_time = time.time() # START CLOCK

# Spawn 50 concurrent client threads
threads = []
for i in range(1, 51):
    t = threading.Thread(target=simulate_client, args=(i,))
    threads.append(t)
    t.start()

for t in threads:
    t.join()

end_time = time.time() # STOP CLOCK
duration = end_time - start_time
ops = (50 * 20) / duration

print(f"Stress test complete in {duration:.2f} seconds.")
print(f"Total Throughput: {ops:.2f} Orders Per Second (OPS).")