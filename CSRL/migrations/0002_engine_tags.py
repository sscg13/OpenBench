from django.db import migrations, models


class Migration(migrations.Migration):

    dependencies = [
        ('CSRL', '0001_initial'),
    ]

    operations = [
        migrations.AddField(
            model_name='engine',
            name='tags',
            field=models.JSONField(blank=True, default=list),
        ),
    ]
