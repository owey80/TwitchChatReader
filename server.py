import zmq
import time

# Citation: ZeroMQ beginner tutorial

context = zmq.Context()
socket = context.socket(zmq.REP)
socket.bind("tcp://*:5555")


def choose_sort_option(enter_a_digit):
    
    sort_options = { "0": "end","1": "raw", "2": "phrase", "3": "username"}
    return sort_options.get(enter_a_digit, "wrong digit")

print("server running...\n")

while True:
    
    enter_a_digit = socket.recv().decode()

    time.sleep(1)

    sort_order = choose_sort_option(enter_a_digit)

    socket.send(sort_order.encode())