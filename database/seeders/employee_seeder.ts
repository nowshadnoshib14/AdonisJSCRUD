import { BaseSeeder } from '@adonisjs/lucid/seeders'
import { EmployeeFactory } from '#database/factories/employee_factory' // আমাদের ফ্যাক্টরি ইমপোর্ট করলাম


export default class extends BaseSeeder {
  async run() {
    // Write your database queries inside the run method
        await EmployeeFactory.createMany(200)

  }
}