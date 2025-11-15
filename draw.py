import matplotlib.pyplot as plt
import csv
import os

def import_table(filename):
    with open(filename, 'r') as f:
        data = list(csv.reader(f))
    x = [int(row[0]) for row in data[1:]]
    y = [float(row[1]) for row in data[1:]]
    return x, y

data_folder = 'data'

images_definitions = {
    'random_data': (
        import_table(f'{data_folder}/merge_random.csv'),
        import_table(f'{data_folder}/mixed_random.csv')
    ),
    'reverse_sorted_data': (
        import_table(f'{data_folder}/merge_reverse_sorted.csv'),
        import_table(f'{data_folder}/mixed_reverse_sorted.csv')
    ),
    'almost_sorted_data': (
        import_table(f'{data_folder}/merge_almost_sorted.csv'),
        import_table(f'{data_folder}/mixed_almost_sorted.csv')
    ),
}

folder_name = 'images'
os.makedirs(folder_name, exist_ok=True)

for key, ((x1, y1), (x2, y2)) in images_definitions.items():
    fig, ax = plt.subplots()
    ax.plot(x1, y1, label='Merge Sort', color='blue')
    ax.plot(x2, y2, label='Mixed Sort', color='orange')
    ax.set_title(f'{key}')
    ax.set_xlabel('Input Size')
    ax.set_ylabel('Time (ms)')
    ax.legend()
    ax.grid(True)
    
    plt.savefig(f'{folder_name}/{key}.png', dpi=300, bbox_inches='tight')
    plt.close(fig)

